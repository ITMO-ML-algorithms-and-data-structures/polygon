#include <algorithm>
#include <queue>
#include "algorithms.h"

// Алгоритм поиска пути в ширину
std::vector<Node*> bfs(Node *start, Node *goal) {
    if (!start || !goal) {
        return {};
    }

    std::queue<Node*> queue;
    std::unordered_map<Node*, Node*> came_from;
    std::unordered_map<Node*, bool> visited;

    queue.push(start);
    visited[start] = true;

    while (!queue.empty()) {
        Node* current = queue.front();
        queue.pop();

        if (current == goal) {
            std::vector<Node*> path;
            for (Node* at = goal; at != nullptr; at = came_from[at]) {
                path.push_back(at);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (const auto& edge : current->edges) {
            Node* neighbor = edge.first;
            if (!visited[neighbor]) {
                queue.push(neighbor);
                visited[neighbor] = true;
                came_from[neighbor] = current;
            }
        }
    }

    return {}; // Путь не найден
}