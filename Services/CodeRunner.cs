using System.ComponentModel;
using System.Diagnostics;
using System.Text;
using System.Text.RegularExpressions;

namespace EmbeddedTrainer.Services;

public enum RunStatus { Passed, Failed, CompileError, TimedOut, Crashed, NoCompiler }

public record TestResult(string Name, bool Passed, string? Detail, string? Expected, string? Actual);
public record BoardStep(string Code, byte Value, byte Lit, string? Note);
public record RunResult(RunStatus Status, IReadOnlyList<TestResult> Tests, IReadOnlyList<BoardStep> Steps, string Compiler);

/// <summary>Compiles the learner's C code with the lesson's tests, runs it and reads the results.</summary>
public partial class CodeRunner(IWebHostEnvironment env, ILogger<CodeRunner> logger)
{
    private static readonly TimeSpan CompileLimit = TimeSpan.FromSeconds(60);
    private static readonly TimeSpan RunLimit = TimeSpan.FromSeconds(5);
    private const int OutputLimit = 64 * 1024;

    public async Task<RunResult> RunAsync(Lesson lesson, string code)
    {
        var unity = Path.Combine(env.ContentRootPath, "tools", "unity");
        var work = Directory.CreateTempSubdirectory("embedded-trainer-").FullName;
        try
        {
            await File.WriteAllTextAsync(Path.Combine(work, "student.c"), code);
            foreach (var file in Directory.GetFiles(lesson.Folder, "*.h").Append(Path.Combine(lesson.Folder, "tests.c")))
                File.Copy(file, Path.Combine(work, Path.GetFileName(file)));

            // A compiler shipped with the app wins over the one on PATH.
            var bundled = Path.Combine(env.ContentRootPath, "tools", "w64devkit", "bin", "gcc.exe");
            var gcc = File.Exists(bundled) ? bundled : "gcc";
            var exe = Path.Combine(work, "task.exe");

            ProcessResult build;
            try
            {
                build = await Execute(gcc, work, CompileLimit, "-std=c11", "-Wall", "-static", "-I", unity,
                    "student.c", "tests.c", Path.Combine(unity, "unity.c"), "-o", exe);
            }
            catch (Win32Exception)
            {
                return new RunResult(RunStatus.NoCompiler, [], [], "");
            }

            if (build.TimedOut || build.ExitCode != 0)
                return new RunResult(RunStatus.CompileError, [], [], build.TimedOut ? "GCC timed out" : build.Error);

            var run = await Execute(exe, work, RunLimit);
            var (tests, steps) = Parse(run.Output);
            var finished = run.Output.Contains(" Tests ") && run.ExitCode is 0 or 1;
            var status = run.TimedOut ? RunStatus.TimedOut
                : !finished || tests.Count == 0 ? RunStatus.Crashed
                : run.ExitCode == 0 && tests.All(t => t.Passed) ? RunStatus.Passed
                : RunStatus.Failed;
            return new RunResult(status, tests, steps, build.Error);
        }
        finally
        {
            try { Directory.Delete(work, recursive: true); }
            catch (Exception e) when (e is IOException or UnauthorizedAccessException)
            {
                logger.LogWarning(e, "Could not delete {Folder}", work);
            }
        }
    }

    private static (List<TestResult>, List<BoardStep>) Parse(string output)
    {
        var tests = new List<TestResult>();
        var steps = new List<BoardStep>();
        foreach (var line in output.Split('\n').Select(l => l.TrimEnd('\r')))
        {
            // @STEP|code|register value, optionally followed by |lit LEDs|note
            if (line.StartsWith("@STEP|") && line.Split('|') is [_, var call, var text, .. var more] && byte.TryParse(text, out var value))
            {
                var lit = more.Length > 0 && byte.TryParse(more[0], out var l) ? l : value;
                steps.Add(new BoardStep(call, value, lit, more.Length > 1 ? more[1] : null));
                continue;
            }
            var m = TestLine().Match(line);
            if (!m.Success) continue;
            var detail = m.Groups[3].Success ? m.Groups[3].Value : null;
            var hex = HexValues().Match(detail ?? "");
            tests.Add(new TestResult(m.Groups[1].Value, m.Groups[2].Value == "PASS", detail,
                hex.Success ? Format(hex.Groups[1].Value) : null,
                hex.Success ? Format(hex.Groups[2].Value) : null));
        }
        return (tests, steps);
    }

    /// <summary>One byte is clearest in binary; wider values stay in hex.</summary>
    private static string Format(string hex) =>
        hex.Length == 2 ? "0b" + Convert.ToString(Convert.ToByte(hex, 16), 2).PadLeft(8, '0') : "0x" + hex;

    [GeneratedRegex(@"^tests\.c:\d+:(\w+):(PASS|FAIL)(?:: ?(.*))?$")]
    private static partial Regex TestLine();

    [GeneratedRegex(@"Expected 0x([0-9A-Fa-f]{2,8}) Was 0x([0-9A-Fa-f]{2,8})\b")]
    private static partial Regex HexValues();

    private record ProcessResult(int ExitCode, bool TimedOut, string Output, string Error);

    private static async Task<ProcessResult> Execute(string file, string folder, TimeSpan limit, params string[] args)
    {
        var info = new ProcessStartInfo(file)
        {
            WorkingDirectory = folder, UseShellExecute = false, CreateNoWindow = true,
            RedirectStandardOutput = true, RedirectStandardError = true,
        };
        foreach (var arg in args) info.ArgumentList.Add(arg);

        using var process = Process.Start(info)!;
        var output = ReadLimited(process.StandardOutput);
        var error = ReadLimited(process.StandardError);
        using var timer = new CancellationTokenSource(limit);
        var timedOut = false;
        try { await process.WaitForExitAsync(timer.Token); }
        catch (OperationCanceledException)
        {
            timedOut = true;
            process.Kill(entireProcessTree: true);
            await process.WaitForExitAsync();
        }
        return new ProcessResult(process.ExitCode, timedOut, await output, await error);
    }

    /// <summary>Keeps the first part of the output and drains the rest, so endless printing can't fill memory.</summary>
    private static async Task<string> ReadLimited(StreamReader reader)
    {
        var text = new StringBuilder();
        var buffer = new char[4096];
        int count;
        while ((count = await reader.ReadAsync(buffer)) > 0)
            if (text.Length < OutputLimit) text.Append(buffer, 0, count);
        return text.ToString();
    }
}
