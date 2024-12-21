#include <queue>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <limits>
#include <algorithm>
#include "algorithms.h"

// Функция эвристики: Евклидово расстояние между двумя точками
double heuristic(Node* a, Node* b) {
    return std::sqrt(std::pow(a->lat - b->lat, 2) + std::pow(a->lon - b->lon, 2));
}

// Алгоритм A*
std::vector<Node*> aStar(Graph& graph, Node* start, Node* goal) {
    if (!start || !goal) {
        return {};
    }

    std::unordered_map<Node*, double> gScore;
    std::unordered_map<Node*, double> fScore;
    std::unordered_map<Node*, Node*> came_from;

    for (const auto& node : graph.nodes) {
        gScore[node.get()] = std::numeric_limits<double>::infinity();
        fScore[node.get()] = std::numeric_limits<double>::infinity();
    }
    gScore[start] = 0.0;
    fScore[start] = heuristic(start, goal);

    using PQElement = std::pair<double, Node*>;
    std::priority_queue<PQElement, std::vector<PQElement>, std::greater<>> openSet;
    openSet.emplace(fScore[start], start);

    while (!openSet.empty()) {
        Node* current = openSet.top().second;
        openSet.pop();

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
            double weight = edge.second;

            double tentative_gScore = gScore[current] + weight;
            if (tentative_gScore < gScore[neighbor]) {
                came_from[neighbor] = current;
                gScore[neighbor] = tentative_gScore;
                fScore[neighbor] = tentative_gScore + heuristic(neighbor, goal);

                openSet.emplace(fScore[neighbor], neighbor);
            }
        }
    }

    return {}; // Путь не найден
}
