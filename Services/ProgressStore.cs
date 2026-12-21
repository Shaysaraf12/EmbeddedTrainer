using System.Text.Json;
using System.Text.Json.Serialization;

namespace EmbeddedTrainer.Services;

public class LessonProgress
{
    public string? Code { get; set; }
    public int HintsShown { get; set; }
    public bool Passed { get; set; }

    /// <summary>The learner opened the solution, so the lesson is marked for another try.</summary>
    public bool SolutionSeen { get; set; }

    public DateTime? OpenedAt { get; set; }

    /// <summary>"done", "revisit" or empty. Also used as a CSS class.</summary>
    [JsonIgnore] public string State => SolutionSeen ? "revisit" : Passed ? "done" : "";
}

/// <summary>Keeps progress in one JSON file in the user's local app data folder.</summary>
public class ProgressStore
{
    private readonly string _path;
    private readonly object _lock = new();
    private readonly Dictionary<string, LessonProgress> _items = new();

    public ProgressStore(IConfiguration config, ILogger<ProgressStore> logger)
    {
        _path = config["ProgressFile"] ?? Path.Combine(
            Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
            "EmbeddedTrainer", "progress.json");
        if (!File.Exists(_path)) return;
        try
        {
            _items = JsonSerializer.Deserialize<Dictionary<string, LessonProgress>>(File.ReadAllText(_path)) ?? new();
        }
        catch (JsonException e)
        {
            // Keep the unreadable file, so that saving does not destroy it.
            File.Copy(_path, _path + ".bad", overwrite: true);
            logger.LogWarning(e, "Progress file could not be read; starting fresh");
        }
    }

    public LessonProgress Get(string id)
    {
        lock (_lock)
        {
            if (!_items.TryGetValue(id, out var item)) _items[id] = item = new LessonProgress();
            return item;
        }
    }

    public void Save()
    {
        lock (_lock)
        {
            Directory.CreateDirectory(Path.GetDirectoryName(_path)!);
            var temp = _path + ".tmp";
            File.WriteAllText(temp, JsonSerializer.Serialize(_items));
            File.Move(temp, _path, overwrite: true);
        }
    }
}
