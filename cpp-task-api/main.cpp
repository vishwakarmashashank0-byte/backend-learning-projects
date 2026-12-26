// C++ Task API — learning project (POSIX sockets, Linux/macOS)
// I am currently learning C++ backend basics; this is a practice project.
// Build & run:
//   g++ -std=c++17 -O2 -o task-api main.cpp && ./task-api
// Then open http://localhost:8082/health
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Task {
    int id;
    std::string title;
    bool done;
};

static std::vector<Task> tasks = {{1, "Learn C++ basics", false}};
static int nextId = 2;

static std::string taskJson(const Task& t) {
    std::ostringstream out;
    out << "{\"id\":" << t.id << ",\"title\":\"" << t.title << "\",\"done\":"
        << (t.done ? "true" : "false") << "}";
    return out.str();
}

static std::string extractTitle(const std::string& body) {
    auto key = body.find("\"title\"");
    if (key == std::string::npos) return "Untitled";
    auto first = body.find('"', body.find(':', key) + 1);
    auto second = body.find('"', first + 1);
    if (first == std::string::npos || second == std::string::npos) return "Untitled";
    return body.substr(first + 1, second - first - 1);
}

static void sendResponse(int client, int code, const std::string& body) {
    std::ostringstream res;
    res << "HTTP/1.1 " << code << " OK\r\n"
        << "Content-Type: application/json\r\n"
        << "Access-Control-Allow-Origin: *\r\n"
        << "Access-Control-Allow-Methods: GET,POST,PUT,DELETE,OPTIONS\r\n"
        << "Access-Control-Allow-Headers: Content-Type\r\n"
        << "Content-Length: " << body.size() << "\r\n\r\n" << body;
    std::string text = res.str();
    send(client, text.c_str(), text.size(), 0);
}

int main() {
    const char* portEnv = std::getenv("PORT");
    int port = portEnv ? std::atoi(portEnv) : 8082;
    int server = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(server, (sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "Bind failed\n";
        return 1;
    }
    listen(server, 16);
    std::cout << "C++ Task API on http://localhost:" << port << "\n";

    while (true) {
        int client = accept(server, nullptr, nullptr);
        if (client < 0) continue;
        char buffer[8192] = {0};
        int n = recv(client, buffer, sizeof(buffer) - 1, 0);
        std::string request(buffer, n > 0 ? n : 0);
        std::istringstream firstLine(request);
        std::string method, path;
        firstLine >> method >> path;
        std::string body;
        auto split = request.find("\r\n\r\n");
        if (split != std::string::npos) body = request.substr(split + 4);

        if (method == "OPTIONS") {
            sendResponse(client, 204, "{}");
        } else if (path == "/health") {
            sendResponse(client, 200, "{\"status\":\"UP\",\"stack\":\"C++\"}");
        } else if (path == "/api/tasks" && method == "GET") {
            std::ostringstream out;
            out << "[";
            for (size_t i = 0; i < tasks.size(); ++i) {
                if (i) out << ",";
                out << taskJson(tasks[i]);
            }
            out << "]";
            sendResponse(client, 200, out.str());
        } else if (path == "/api/tasks" && method == "POST") {
            Task task{nextId++, extractTitle(body), body.find("true") != std::string::npos};
            tasks.push_back(task);
            sendResponse(client, 201, taskJson(task));
        } else if (path.rfind("/api/tasks/", 0) == 0) {
            int id = std::atoi(path.substr(11).c_str());
            bool found = false;
            for (auto it = tasks.begin(); it != tasks.end(); ++it) {
                if (it->id != id) continue;
                found = true;
                if (method == "GET") {
                    sendResponse(client, 200, taskJson(*it));
                } else if (method == "PUT") {
                    it->title = extractTitle(body);
                    it->done = body.find("true") != std::string::npos;
                    sendResponse(client, 200, taskJson(*it));
                } else if (method == "DELETE") {
                    tasks.erase(it);
                    sendResponse(client, 200, "{\"deleted\":" + std::to_string(id) + "}");
                }
                break;
            }
            if (!found) sendResponse(client, 404, "{\"error\":\"Task not found\"}");
        } else {
            sendResponse(client, 404, "{\"error\":\"Not found\"}");
        }
        close(client);
    }
}
