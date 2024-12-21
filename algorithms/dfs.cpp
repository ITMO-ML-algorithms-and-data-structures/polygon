#include <algorithm>
#include <stack>
#include "algorithms.h"

// Алгоритм поиска пути в глубину
std::vector<Node*> dfs(Node* start, Node* goal) {
    if (!start || !goal) {
        return {};
    }

    std::unordered_map<Node*, bool> visited;
    std::unordered_map<Node*, Node*> came_from;
    std::stack<Node*> stack;

    stack.push(start);
    visited[start] = true;

    while (!stack.empty()) {
        Node* current = stack.top();
        stack.pop();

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
                stack.push(neighbor);
                visited[neighbor] = true;
                came_from[neighbor] = current;
            }
        }
    }

    return {}; // Путь не найден
}
