#include <vector>
#include <queue>
#include <unordered_set>

size_t bfs(std::unordered_map<Coordinate, Node*>& nodes, Node* start) {
    std::queue<Node*> q;
    std::unordered_set<Node*> visited;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        for (const auto& edge : current->edges) {
            Node* neighbor = edge.first;
            if (visited.find(neighbor) == visited.end()) {
                q.push(neighbor);
                visited.insert(neighbor);
            }
        }
    }
    return visited.size();
}