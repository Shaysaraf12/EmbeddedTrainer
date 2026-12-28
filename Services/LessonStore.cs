using System.Text.Json;
using System.Text.RegularExpressions;
using Markdig;

namespace EmbeddedTrainer.Services;

/// <summary>
/// Waves, if any, are drawn in the scope before the first run. Language is "c" or "cpp".
/// Kind "quiz" is a lesson of questions only, with no code. Board false hides the virtual board.
/// </summary>
public record LessonMeta(string Title, string Short, string Register, Dictionary<string, string> Tests, string[] Hints,
    Wave[]? Waves = null, string Language = "c", string Kind = "code", bool Board = true)
{
    public bool IsCpp => Language == "cpp";
    public bool IsPython => Language == "python";
    public bool IsQuiz => Kind == "quiz";
    public string StudentFile => IsCpp ? "student.cpp" : IsPython ? "student.py" : "student.c";
}

public record Lesson(string Id, string Folder, LessonMeta Meta, IReadOnlyList<ReadmePart> Readme, string[] HintsHtml,
    string Starter, string Solution, string SolutionHtml, IReadOnlyDictionary<string, ExtraPage> Extras,
    IReadOnlyList<SourceFile> Headers);

/// <summary>A file the learner's code includes, such as tim.h, shown read-only next to student.c.</summary>
public record SourceFile(string Name, string Text);

/// <summary>A piece of the lesson text: either HTML or a question the learner answers by clicking.</summary>
public record ReadmePart(string? Html, Quiz? Quiz);

public record Quiz(string QuestionHtml, IReadOnlyList<QuizOption> Options);
public record QuizOption(string Html, bool Correct, string FeedbackHtml);

/// <summary>A track is a folder under Lessons/ with a track.json and one folder per lesson.</summary>
/// <summary>Art is the picture on the home card: "board", "scheduler" or "code".</summary>
public record Track(string Id, string Title, string Description, IReadOnlyList<Lesson> Lessons, string[] Upcoming, string Art = "board");

public record TrackMeta(int Order, string Title, string Description, string[] Upcoming, string Art = "board");

/// <summary>A longer explanation on its own page, linked from the lesson as lesson/{id}/more/{name}.</summary>
public record ExtraPage(string Title, string Html);

/// <summary>Loads every track under Lessons/, and every lesson in it.</summary>
public partial class LessonStore
{
    private static readonly MarkdownPipeline Pipeline =
        new MarkdownPipelineBuilder().UsePipeTables().DisableHtml().Build();

    private static readonly JsonSerializerOptions Json = new(JsonSerializerDefaults.Web);

    public IReadOnlyList<Track> Tracks { get; }

    /// <summary>All lessons of all tracks. Lesson ids are unique across tracks.</summary>
    public IReadOnlyList<Lesson> Lessons { get; }

    public LessonStore(IWebHostEnvironment env)
    {
        Tracks = Directory.GetDirectories(Path.Combine(env.ContentRootPath, "Lessons"))
            .Select(LoadTrack).OrderBy(t => t.Order).Select(t => t.Track).ToList();
        Lessons = Tracks.SelectMany(t => t.Lessons).ToList();
    }

    public Track TrackOf(Lesson lesson) => Tracks.First(t => t.Lessons.Contains(lesson));

    private static (int Order, Track Track) LoadTrack(string folder)
    {
        var meta = JsonSerializer.Deserialize<TrackMeta>(File.ReadAllText(Path.Combine(folder, "track.json")), Json)!;
        var lessons = Directory.GetDirectories(folder).Order().Select(Load).ToList();
        return (meta.Order, new Track(Path.GetFileName(folder), meta.Title, meta.Description, lessons, meta.Upcoming, meta.Art));
    }

    private static Lesson Load(string folder)
    {
        string Read(string name) => File.ReadAllText(Path.Combine(folder, name));
        // A lesson of questions only has no code files.
        string ReadIfThere(string name) => File.Exists(Path.Combine(folder, name)) ? Read(name) : "";
        string Html(string markdown) => Isolate(Markdown.ToHtml(markdown, Pipeline));

        var meta = JsonSerializer.Deserialize<LessonMeta>(Read("lesson.json"), Json)!;
        var more = Path.Combine(folder, "more");
        var extras = (Directory.Exists(more) ? Directory.GetFiles(more, "*.md") : [])
            .ToDictionary(file => Path.GetFileNameWithoutExtension(file), file => Extra(File.ReadAllText(file)));
        return new Lesson(Path.GetFileName(folder), folder, meta, Parts(Read("README.md")),
            meta.Hints.Select(Html).ToArray(), ReadIfThere(meta.StudentFile.Replace("student", "starter")),
            ReadIfThere(meta.StudentFile.Replace("student", "solution")), Html(ReadIfThere("solution.md")), extras,
            Directory.GetFiles(folder, "*.h").Concat(Directory.GetFiles(folder, "*.hpp")).Order().Select(f => new SourceFile(Path.GetFileName(f), File.ReadAllText(f))).ToList());
    }

    // A ```quiz block is a question line, then one line per answer:
    //   + right answer | why       - wrong answer | why
    private static List<ReadmePart> Parts(string markdown)
    {
        var parts = new List<ReadmePart>();
        var pieces = QuizBlock().Split(markdown.ReplaceLineEndings("\n"));
        for (var i = 0; i < pieces.Length; i++)
        {
            if (i % 2 == 0)
            {
                if (pieces[i].Trim().Length > 0) parts.Add(new ReadmePart(Isolate(Markdown.ToHtml(pieces[i], Pipeline)), null));
                continue;
            }
            var lines = pieces[i].Split('\n', StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);
            var question = string.Join(' ', lines.TakeWhile(l => !l.StartsWith("+ ") && !l.StartsWith("- ")));
            var options = lines.Where(l => l.StartsWith("+ ") || l.StartsWith("- ")).Select(l =>
            {
                var (answer, why) = l[2..].Split(" | ", 2) is [var a, var w] ? (a, w) : (l[2..], "");
                return new QuizOption(Inline(answer), l[0] == '+', Inline(why));
            }).ToList();
            parts.Add(new ReadmePart(null, new Quiz(Inline(question), options)));
        }
        return parts;
    }

    // One line of markdown, without the paragraph around it.
    private static string Inline(string markdown)
    {
        var html = Isolate(Markdown.ToHtml(markdown, Pipeline)).Trim();
        return html.StartsWith("<p>") && html.EndsWith("</p>") ? html[3..^4] : html;
    }

    [GeneratedRegex(@"^```quiz\n(.*?)\n```[ \t]*$", RegexOptions.Multiline | RegexOptions.Singleline)]
    private static partial Regex QuizBlock();

    // The first line, "# title", becomes the page title.
    private static ExtraPage Extra(string markdown)
    {
        var lines = markdown.ReplaceLineEndings("\n").Split('\n', 2);
        return new ExtraPage(lines[0].TrimStart('#', ' '), Isolate(Markdown.ToHtml(lines.ElementAtOrDefault(1) ?? "", Pipeline)));
    }

    // Hebrew runs right to left, which would show "16 MHz" as "MHz 16".
    // <bdi> keeps a number and the English words after it in their own order. Code is left alone.
    private static string Isolate(string html)
    {
        var parts = Tag().Split(html);
        var inCode = 0;
        for (var i = 0; i < parts.Length; i++)
        {
            var part = parts[i];
            if (part.StartsWith("<code") || part.StartsWith("<pre")) inCode++;
            else if (part.StartsWith("</code") || part.StartsWith("</pre")) inCode--;
            else if (inCode == 0 && !part.StartsWith('<')) parts[i] = NumberWithEnglish().Replace(part, "<bdi>$0</bdi>");
        }
        return string.Concat(parts);
    }

    [GeneratedRegex("(<[^>]*>)")]
    private static partial Regex Tag();

    [GeneratedRegex(@"(?<![A-Za-z\d.,])\d[\d,.]*\s+[A-Za-z][A-Za-z0-9-]*(?:\s+[A-Za-z][A-Za-z0-9-]*)*")]
    private static partial Regex NumberWithEnglish();
}
