#include <unordered_map>
#include <algorithm>

std::vector<Node*> dijkstra(std::unordered_map<Coordinate, Node*>& nodes, Node* start, Node* end) {
    std::unordered_map<Node*, long double> dist;
    std::unordered_map<Node*, Node*> prev;

    for (const auto& pair : nodes) {
        dist[pair.second] = std::numeric_limits<long double>::max();
        prev[pair.second] = nullptr;
    }

    dist[start] = 0;

    // спасибо codestral
    std::priority_queue<std::pair<long double, Node*>,
            std::vector<std::pair<long double, Node*>>, 
            std::greater<std::pair<long double, Node*>>> pq;
            
    pq.push({0, start});

    while (!pq.empty()) {
        std::pair<long double, Node*> el = pq.top();
        Node* currNode = el.second; long double currDist = el.first;
        pq.pop();

        if (currNode == end) break; // ливаем если нашли конец

        for (const auto& edge : currNode->edges) {
            Node* neighbor = edge.first;
            long double w = edge.second->lat;
            long double newDist = currDist + w;

            if (newDist < dist[neighbor]) {
                dist[neighbor] = newDist;
                prev[neighbor] = currNode;
                pq.push({newDist, neighbor});
            }
        }
    }

    std::vector<Node*> path;
    for (Node* at = end; at != nullptr; at = prev[at]) {
        path.push_back(at);
    }
    std::reverse(path.begin(), path.end());
    return (path.empty()) ? std::vector<Node*>{} : path;
}
