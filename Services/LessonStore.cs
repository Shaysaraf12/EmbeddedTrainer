using System.Text.Json;
using Markdig;

namespace EmbeddedTrainer.Services;

public record LessonMeta(string Title, string Short, string Register, Dictionary<string, string> Tests, string[] Hints);

public record Lesson(string Id, string Folder, LessonMeta Meta, string ReadmeHtml, string[] HintsHtml,
    string Starter, string Solution, string SolutionHtml);

/// <summary>Loads every folder under Lessons/.</summary>
public class LessonStore
{
    private static readonly MarkdownPipeline Pipeline =
        new MarkdownPipelineBuilder().UsePipeTables().DisableHtml().Build();

    private static readonly JsonSerializerOptions Json = new(JsonSerializerDefaults.Web);

    /// <summary>Lessons that are planned but not written yet.</summary>
    public static readonly string[] Upcoming = ["כפתור", "טיימר ו-PWM", "פסיקות", "UART", "I2C", "מתזמן"];

    public IReadOnlyList<Lesson> Lessons { get; }

    public LessonStore(IWebHostEnvironment env)
    {
        Lessons = Directory.GetDirectories(Path.Combine(env.ContentRootPath, "Lessons"))
            .Order().Select(Load).ToList();
    }

    private static Lesson Load(string folder)
    {
        string Read(string name) => File.ReadAllText(Path.Combine(folder, name));
        string Html(string markdown) => Markdown.ToHtml(markdown, Pipeline);

        var meta = JsonSerializer.Deserialize<LessonMeta>(Read("lesson.json"), Json)!;
        return new Lesson(Path.GetFileName(folder), folder, meta, Html(Read("README.md")),
            meta.Hints.Select(Html).ToArray(), Read("starter.c"), Read("solution.c"), Html(Read("solution.md")));
    }
}
