#include <vector>
#include <stack>
#include <unordered_set>

size_t dfs(std::unordered_map<Coordinate, Node*>& nodes, Node* start) {
    std::stack<Node*> s;
    std::unordered_set<Node*> visited;

    s.push(start);
    visited.insert(start);

    while (!s.empty()) {
        Node* current = s.top();
        s.pop();

        for (const auto& edge : current->edges) {
            Node* neighbor = edge.first;
            if (visited.find(neighbor) == visited.end()) {
                s.push(neighbor);
                visited.insert(neighbor);
            }
        }
    }
    return visited.size();
}