# Backend Learning Projects

Hi! I'm **currently learning** backend development. This repo contains small, honest practice projects — the same simple **Task API** built in six different stacks, plus one shared frontend. These are learning exercises, not production apps: data is kept in memory and resets when the server restarts.

## Projects

| Folder | Stack | Run | URL |
|---|---|---|---|
| [`node-task-api`](node-task-api) | Node.js (built-in `http`, no dependencies) | `node server.js` | http://localhost:3000 |
| [`python-task-api`](python-task-api) | Python (standard library) | `python app.py` | http://localhost:8000 |
| [`dotnet-task-api`](dotnet-task-api) | C# / ASP.NET Core minimal API | `dotnet run` | http://localhost:5000 |
| [`go-task-api`](go-task-api) | Go (standard library) | `go run main.go` | http://localhost:8081 |
| [`php-task-api`](php-task-api) | PHP (built-in server) | `php -S localhost:8001 index.php` | http://localhost:8001 |
| [`cpp-task-api`](cpp-task-api) | C++ (POSIX sockets, Linux/macOS) | `g++ -std=c++17 -O2 -o task-api main.cpp && ./task-api` | http://localhost:8082 |
| [`frontend`](frontend) | HTML/CSS/JS | Open `index.html` in a browser | — |

## API (same in every stack)

- `GET /health` — health check
- `GET /api/tasks` — list tasks
- `GET /api/tasks/{id}` — get one task
- `POST /api/tasks` — create (`{"title": "...", "done": false}`)
- `PUT /api/tasks/{id}` — update
- `DELETE /api/tasks/{id}` — delete

## What I'm learning

- How routing, JSON and CORS work in each language
- REST basics: status codes, CRUD, request bodies
- Comparing the same feature across stacks, including lower-level sockets in C++

## Next steps

- Add a real database (SQLite first)
- Add input validation and tests
- Deploy one version and link it here
