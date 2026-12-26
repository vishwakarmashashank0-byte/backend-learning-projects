// Go Task API — learning project (standard library only)
// Run: go run main.go   then open http://localhost:8081/health
package main

import (
	"encoding/json"
	"fmt"
	"net/http"
	"os"
	"strconv"
	"strings"
)

type Task struct {
	ID    int    `json:"id"`
	Title string `json:"title"`
	Done  bool   `json:"done"`
}

var tasks = []Task{{ID: 1, Title: "Learn Go basics", Done: false}}
var nextID = 2

func send(w http.ResponseWriter, code int, data interface{}) {
	w.Header().Set("Content-Type", "application/json")
	w.Header().Set("Access-Control-Allow-Origin", "*")
	w.Header().Set("Access-Control-Allow-Methods", "GET,POST,PUT,DELETE,OPTIONS")
	w.Header().Set("Access-Control-Allow-Headers", "Content-Type")
	w.WriteHeader(code)
	json.NewEncoder(w).Encode(data)
}

func handler(w http.ResponseWriter, r *http.Request) {
	if r.Method == http.MethodOptions {
		send(w, 204, map[string]string{})
		return
	}
	if r.URL.Path == "/health" {
		send(w, 200, map[string]string{"status": "UP", "stack": "Go"})
		return
	}
	parts := strings.FieldsFunc(r.URL.Path, func(c rune) bool { return c == '/' })
	if len(parts) < 2 || parts[0] != "api" || parts[1] != "tasks" {
		send(w, 404, map[string]string{"error": "Not found"})
		return
	}
	id := 0
	if len(parts) > 2 {
		id, _ = strconv.Atoi(parts[2])
	}
	switch r.Method {
	case http.MethodGet:
		if id == 0 {
			send(w, 200, tasks)
			return
		}
		for _, t := range tasks {
			if t.ID == id {
				send(w, 200, t)
				return
			}
		}
		send(w, 404, map[string]string{"error": "Task not found"})
	case http.MethodPost:
		var t Task
		json.NewDecoder(r.Body).Decode(&t)
		t.ID = nextID
		nextID++
		if t.Title == "" {
			t.Title = "Untitled"
		}
		tasks = append(tasks, t)
		send(w, 201, t)
	case http.MethodPut:
		var update Task
		json.NewDecoder(r.Body).Decode(&update)
		for i := range tasks {
			if tasks[i].ID == id {
				tasks[i].Title = update.Title
				tasks[i].Done = update.Done
				send(w, 200, tasks[i])
				return
			}
		}
		send(w, 404, map[string]string{"error": "Task not found"})
	case http.MethodDelete:
		kept := []Task{}
		for _, t := range tasks {
			if t.ID != id {
				kept = append(kept, t)
			}
		}
		tasks = kept
		send(w, 200, map[string]int{"deleted": id})
	}
}

func main() {
	port := os.Getenv("PORT")
	if port == "" {
		port = "8081"
	}
	fmt.Println("Go Task API on http://localhost:" + port)
	http.HandleFunc("/", handler)
	http.ListenAndServe(":"+port, nil)
}
