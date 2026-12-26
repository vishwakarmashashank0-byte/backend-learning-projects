// Node Task API — learning project (no external dependencies)
// Run: node server.js   then open http://localhost:3000/health
const http = require('http');
let tasks = [{ id: 1, title: 'Learn Node basics', done: false }];
let nextId = 2;
const send = (res, code, data) => {
  res.writeHead(code, { 'Content-Type': 'application/json', 'Access-Control-Allow-Origin': '*', 'Access-Control-Allow-Methods': 'GET,POST,PUT,DELETE,OPTIONS', 'Access-Control-Allow-Headers': 'Content-Type' });
  res.end(JSON.stringify(data));
};
const body = req => new Promise(resolve => { let d = ''; req.on('data', c => d += c); req.on('end', () => resolve(d ? JSON.parse(d) : {})); });
const server = http.createServer(async (req, res) => {
  if (req.method === 'OPTIONS') return send(res, 204, {});
  const parts = req.url.split('/').filter(Boolean);
  if (req.url === '/health') return send(res, 200, { status: 'UP', stack: 'Node' });
  if (parts[0] === 'api' && parts[1] === 'tasks') {
    const id = Number(parts[2]);
    if (req.method === 'GET' && !id) return send(res, 200, tasks);
    if (req.method === 'POST') { const b = await body(req); const t = { id: nextId++, title: b.title || 'Untitled', done: !!b.done }; tasks.push(t); return send(res, 201, t); }
    const task = tasks.find(t => t.id === id);
    if (!task) return send(res, 404, { error: 'Task not found' });
    if (req.method === 'GET') return send(res, 200, task);
    if (req.method === 'PUT') { Object.assign(task, await body(req)); return send(res, 200, task); }
    if (req.method === 'DELETE') { tasks = tasks.filter(t => t.id !== id); return send(res, 200, { deleted: id }); }
  }
  send(res, 404, { error: 'Not found' });
});
const PORT = process.env.PORT || 3000;
server.listen(PORT, () => console.log('Node Task API on http://localhost:' + PORT));
