using EmbeddedTrainer.Components;
using EmbeddedTrainer.Services;

var builder = WebApplication.CreateBuilder(args);

// This app compiles and runs code, so it must only be reachable from this computer.
builder.WebHost.ConfigureKestrel(k => k.ListenLocalhost(builder.Configuration.GetValue("Port", 5071)));

builder.Services.AddRazorComponents().AddInteractiveServerComponents();
builder.Services.AddSingleton<LessonStore>();
builder.Services.AddSingleton<ProgressStore>();
builder.Services.AddSingleton<CodeRunner>();

var app = builder.Build();

if (!app.Environment.IsDevelopment())
    app.UseExceptionHandler("/Error", createScopeForErrors: true);

app.UseStaticFiles();
app.UseAntiforgery();
app.MapRazorComponents<App>().AddInteractiveServerRenderMode();
app.Run();
