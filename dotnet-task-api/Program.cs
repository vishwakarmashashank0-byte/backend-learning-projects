// .NET Task API — learning project (ASP.NET Core minimal API)
// Run: dotnet run   then open http://localhost:5000/health
var builder = WebApplication.CreateBuilder(args);
builder.Services.AddCors(o => o.AddDefaultPolicy(p => p.AllowAnyOrigin().AllowAnyMethod().AllowAnyHeader()));
var app = builder.Build();
app.UseCors();

var tasks = new List<TaskItem> { new(1, "Learn .NET basics", false) };
var nextId = 2;

app.MapGet("/health", () => Results.Ok(new { status = "UP", stack = ".NET" }));
app.MapGet("/api/tasks", () => Results.Ok(tasks));
app.MapGet("/api/tasks/{id:int}", (int id) =>
    tasks.FirstOrDefault(t => t.Id == id) is { } task ? Results.Ok(task) : Results.NotFound(new { error = "Task not found" }));
app.MapPost("/api/tasks", (TaskInput input) =>
{
    var task = new TaskItem(nextId++, string.IsNullOrWhiteSpace(input.Title) ? "Untitled" : input.Title, input.Done);
    tasks.Add(task);
    return Results.Created($"/api/tasks/{task.Id}", task);
});
app.MapPut("/api/tasks/{id:int}", (int id, TaskInput input) =>
{
    var index = tasks.FindIndex(t => t.Id == id);
    if (index < 0) return Results.NotFound(new { error = "Task not found" });
    tasks[index] = tasks[index] with { Title = input.Title, Done = input.Done };
    return Results.Ok(tasks[index]);
});
app.MapDelete("/api/tasks/{id:int}", (int id) =>
{
    tasks.RemoveAll(t => t.Id == id);
    return Results.Ok(new { deleted = id });
});

var port = Environment.GetEnvironmentVariable("PORT") ?? "5000";
app.Run($"http://0.0.0.0:{port}");

record TaskItem(int Id, string Title, bool Done);
record TaskInput(string Title, bool Done);
