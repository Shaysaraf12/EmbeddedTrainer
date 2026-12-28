using System.ComponentModel;
using System.Diagnostics;
using System.Text;
using System.Text.RegularExpressions;

namespace EmbeddedTrainer.Services;

public enum RunStatus { Passed, Failed, CompileError, TimedOut, Crashed, NoCompiler }

public record TestResult(string Name, bool Passed, string? Detail, string? Expected, string? Actual);
/// <summary>Level is how bright the lit LEDs are, 0 to 100, when PWM dims them.</summary>
public record BoardStep(string Code, byte Value, byte Lit, string? Note, int? Level = null);
/// <summary>A signal over time, one 0 or 1 per millisecond, drawn in the scope under the board.</summary>
public record Wave(string Label, string Bits, WaveMark[]? Marks = null);

/// <summary>A label over part of a wave, from tick From up to tick To.</summary>
public record WaveMark(int From, int To, string Text);
public record RunResult(RunStatus Status, IReadOnlyList<TestResult> Tests, IReadOnlyList<BoardStep> Steps,
    IReadOnlyList<Wave> Waves, string Compiler);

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
            if (lesson.Meta.IsPython)
                return await RunPython(lesson, code, work);

            var cpp = lesson.Meta.IsCpp;
            await File.WriteAllTextAsync(Path.Combine(work, lesson.Meta.StudentFile), code);
            var testsFile = cpp ? "tests.cpp" : "tests.c";
            foreach (var file in Directory.GetFiles(lesson.Folder, "*.h").Concat(Directory.GetFiles(lesson.Folder, "*.hpp"))
                         .Append(Path.Combine(lesson.Folder, testsFile)))
                File.Copy(file, Path.Combine(work, Path.GetFileName(file)));

            // A compiler shipped with the app wins over the one on PATH.
            var name = cpp ? "g++" : "gcc";
            var bundled = Path.Combine(env.ContentRootPath, "tools", "w64devkit", "bin", name + ".exe");
            var compiler = File.Exists(bundled) ? bundled : name;
            var exe = Path.Combine(work, "task.exe");

            // C++ tests include student.cpp themselves, so they can use the learner's classes directly.
            string[] args = cpp
                ? ["-std=c++17", "-Wall", "-static", "-I", unity, "tests.cpp", "-x", "c++", Path.Combine(unity, "unity.c"), "-o", exe]
                : ["-std=c11", "-Wall", "-static", "-I", unity, "student.c", "tests.c", Path.Combine(unity, "unity.c"), "-o", exe];

            ProcessResult build;
            try
            {
                build = await Execute(compiler, work, CompileLimit, args);
            }
            catch (Win32Exception)
            {
                return new RunResult(RunStatus.NoCompiler, [], [], [], "");
            }

            if (build.TimedOut || build.ExitCode != 0)
                return new RunResult(RunStatus.CompileError, [], [], [], build.TimedOut ? "GCC timed out" : build.Error);

            var run = await Execute(exe, work, RunLimit);
            var (tests, steps, waves) = Parse(run.Output);
            var finished = run.Output.Contains(" Tests ") && run.ExitCode is 0 or 1;
            var status = run.TimedOut ? RunStatus.TimedOut
                : !finished || tests.Count == 0 ? RunStatus.Crashed
                : run.ExitCode == 0 && tests.All(t => t.Passed) ? RunStatus.Passed
                : RunStatus.Failed;
            return new RunResult(status, tests, steps, waves, build.Error);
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

    private const int WaveLimit = 400;

    // Python has no compile step: run the tests, and treat an error before any test ran
    // (a syntax error, a bad import) the way a compile error is treated.
    private async Task<RunResult> RunPython(Lesson lesson, string code, string work)
    {
        await File.WriteAllTextAsync(Path.Combine(work, "student.py"), code);
        File.Copy(Path.Combine(lesson.Folder, "tests.py"), Path.Combine(work, "tests.py"));
        File.Copy(Path.Combine(env.ContentRootPath, "tools", "pycheck", "check.py"), Path.Combine(work, "check.py"));

        ProcessResult run;
        try
        {
            run = await Execute("python", work, RunLimit, "-B", "-E", "-s", "-X", "utf8", "tests.py");
        }
        catch (Win32Exception)
        {
            return new RunResult(RunStatus.NoCompiler, [], [], [], "");
        }

        var (tests, steps, waves) = Parse(run.Output);
        if (run.TimedOut)
            return new RunResult(RunStatus.TimedOut, tests, steps, waves, "");
        if (tests.Count == 0)
            return new RunResult(run.Error.Contains("Error") ? RunStatus.CompileError : RunStatus.Crashed, [], [], [], LastLines(run.Error, 12));
        var status = run.ExitCode == 0 && tests.All(t => t.Passed) ? RunStatus.Passed : RunStatus.Failed;
        return new RunResult(status, tests, steps, waves, LastLines(run.Error, 12));
    }

    // A Python error ends with the useful part: the file, the line and the message.
    private static string LastLines(string text, int count) =>
        string.Join('\n', text.TrimEnd().Split('\n').TakeLast(count));

    private static (List<TestResult>, List<BoardStep>, List<Wave>) Parse(string output)
    {
        var tests = new List<TestResult>();
        var steps = new List<BoardStep>();
        var waves = new List<Wave>();
        foreach (var line in output.Split('\n').Select(l => l.TrimEnd('\r')))
        {
            // @STEP|code|register value, optionally followed by |lit LEDs|note|brightness
            if (line.StartsWith("@STEP|") && line.Split('|') is [_, var call, var text, .. var more] && byte.TryParse(text, out var value))
            {
                var lit = more.Length > 0 && byte.TryParse(more[0], out var l) ? l : value;
                int? level = more.Length > 2 && int.TryParse(more[2], out var b) ? Math.Clamp(b, 0, 100) : null;
                steps.Add(new BoardStep(call, value, lit, more.Length > 1 ? more[1] : null, level));
                continue;
            }
            // @WAVE|label|0110...
            if (line.StartsWith("@WAVE|") && line.Split('|') is [_, var label, var bits]
                && bits.Length is > 0 and <= WaveLimit && bits.All(c => c is '0' or '1') && waves.Count < 6)
            {
                waves.Add(new Wave(label, bits));
                continue;
            }
            var m = TestLine().Match(line);
            if (!m.Success) continue;
            var detail = m.Groups[3].Success ? m.Groups[3].Value : null;
            var hex = HexValues().Match(detail ?? "");
            var number = NumberValues().Match(detail ?? "");
            var quoted = TextValues().Match(detail ?? "");
            var (expected, actual) = hex.Success ? (Format(hex.Groups[1].Value), Format(hex.Groups[2].Value))
                : number.Success ? (number.Groups[1].Value, number.Groups[2].Value)
                : quoted.Success ? ($"\"{quoted.Groups[1].Value}\"", $"\"{quoted.Groups[2].Value}\"")
                : ((string?)null, (string?)null);
            tests.Add(new TestResult(m.Groups[1].Value, m.Groups[2].Value == "PASS", detail, expected, actual));
        }
        return (tests, steps, waves);
    }

    /// <summary>One byte is clearest in binary; wider values stay in hex.</summary>
    private static string Format(string hex) =>
        hex.Length == 2 ? "0b" + Convert.ToString(Convert.ToByte(hex, 16), 2).PadLeft(8, '0') : "0x" + hex;

    [GeneratedRegex(@"^tests\.(?:c|cpp|py):\d+:(\w+):(PASS|FAIL)(?:: ?(.*))?$")]
    private static partial Regex TestLine();

    [GeneratedRegex(@"Expected 0x([0-9A-Fa-f]{2,8}) Was 0x([0-9A-Fa-f]{2,8})\b")]
    private static partial Regex HexValues();

    [GeneratedRegex(@"^Expected (-?\d+) Was (-?\d+)$")]
    private static partial Regex NumberValues();

    [GeneratedRegex(@"^Expected '(.*)' Was '(.*)'$")]
    private static partial Regex TextValues();

    private record ProcessResult(int ExitCode, bool TimedOut, string Output, string Error);

    private static async Task<ProcessResult> Execute(string file, string folder, TimeSpan limit, params string[] args)
    {
        var info = new ProcessStartInfo(file)
        {
            WorkingDirectory = folder, UseShellExecute = false, CreateNoWindow = true,
            RedirectStandardOutput = true, RedirectStandardError = true,
            // The C programs print UTF-8, such as the Hebrew labels of the scope.
            StandardOutputEncoding = Encoding.UTF8, StandardErrorEncoding = Encoding.UTF8,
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
