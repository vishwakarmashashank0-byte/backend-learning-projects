<?php
// PHP Task API — learning project
// Run: php -S localhost:8001 index.php   then open http://localhost:8001/health
session_start();
if (!isset($_SESSION['tasks'])) {
    $_SESSION['tasks'] = [['id' => 1, 'title' => 'Learn PHP basics', 'done' => false]];
    $_SESSION['nextId'] = 2;
}
header('Content-Type: application/json');
header('Access-Control-Allow-Origin: *');
header('Access-Control-Allow-Methods: GET,POST,PUT,DELETE,OPTIONS');
header('Access-Control-Allow-Headers: Content-Type');
$method = $_SERVER['REQUEST_METHOD'];
$path = parse_url($_SERVER['REQUEST_URI'], PHP_URL_PATH);
$parts = array_values(array_filter(explode('/', $path)));
function send($code, $data) { http_response_code($code); echo json_encode($data); exit; }
if ($method === 'OPTIONS') send(204, []);
if ($path === '/health') send(200, ['status' => 'UP', 'stack' => 'PHP']);
if (count($parts) >= 2 && $parts[0] === 'api' && $parts[1] === 'tasks') {
    $id = isset($parts[2]) ? intval($parts[2]) : null;
    $input = json_decode(file_get_contents('php://input'), true) ?: [];
    if ($method === 'GET' && !$id) send(200, array_values($_SESSION['tasks']));
    if ($method === 'POST') {
        $task = ['id' => $_SESSION['nextId']++, 'title' => $input['title'] ?? 'Untitled', 'done' => !empty($input['done'])];
        $_SESSION['tasks'][] = $task;
        send(201, $task);
    }
    foreach ($_SESSION['tasks'] as $i => $task) {
        if ($task['id'] === $id) {
            if ($method === 'GET') send(200, $task);
            if ($method === 'PUT') { $_SESSION['tasks'][$i] = array_merge($task, $input); send(200, $_SESSION['tasks'][$i]); }
            if ($method === 'DELETE') { unset($_SESSION['tasks'][$i]); send(200, ['deleted' => $id]); }
        }
    }
    send(404, ['error' => 'Task not found']);
}
send(404, ['error' => 'Not found']);
