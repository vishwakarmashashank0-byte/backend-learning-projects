"""Python Task API — learning project (standard library only).
Run: python app.py   then open http://localhost:8000/health
"""
import json
import os
from http.server import BaseHTTPRequestHandler, HTTPServer

tasks = [{"id": 1, "title": "Learn Python basics", "done": False}]
next_id = 2


class Handler(BaseHTTPRequestHandler):
    def _send(self, code, data):
        body = json.dumps(data).encode()
        self.send_response(code)
        self.send_header("Content-Type", "application/json")
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Methods", "GET,POST,PUT,DELETE,OPTIONS")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")
        self.end_headers()
        self.wfile.write(body)

    def _body(self):
        length = int(self.headers.get("Content-Length") or 0)
        return json.loads(self.rfile.read(length) or b"{}")

    def _parts(self):
        return [p for p in self.path.split("/") if p]

    def do_OPTIONS(self):
        self._send(204, {})

    def do_GET(self):
        if self.path == "/health":
            return self._send(200, {"status": "UP", "stack": "Python"})
        parts = self._parts()
        if parts[:2] == ["api", "tasks"]:
            if len(parts) == 2:
                return self._send(200, tasks)
            task = next((t for t in tasks if t["id"] == int(parts[2])), None)
            return self._send(200 if task else 404, task or {"error": "Task not found"})
        self._send(404, {"error": "Not found"})

    def do_POST(self):
        global next_id
        if self._parts()[:2] == ["api", "tasks"]:
            data = self._body()
            task = {"id": next_id, "title": data.get("title", "Untitled"), "done": bool(data.get("done"))}
            next_id += 1
            tasks.append(task)
            return self._send(201, task)
        self._send(404, {"error": "Not found"})

    def do_PUT(self):
        parts = self._parts()
        task = next((t for t in tasks if len(parts) > 2 and t["id"] == int(parts[2])), None)
        if not task:
            return self._send(404, {"error": "Task not found"})
        task.update(self._body())
        self._send(200, task)

    def do_DELETE(self):
        parts = self._parts()
        task_id = int(parts[2]) if len(parts) > 2 else None
        tasks[:] = [t for t in tasks if t["id"] != task_id]
        self._send(200, {"deleted": task_id})


if __name__ == "__main__":
    port = int(os.environ.get("PORT", "8000"))
    print(f"Python Task API on http://localhost:{port}")
    HTTPServer(("", port), Handler).serve_forever()
