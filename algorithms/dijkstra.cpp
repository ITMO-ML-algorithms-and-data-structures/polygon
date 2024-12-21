#include <queue>
#include <unordered_map>
#include <vector>
#include <limits>
#include <algorithm>
#include "algorithms.h"

// Алгоритм Дейкстры
std::vector<Node*> dijkstra(Graph& graph, Node* start, Node* goal) {
    if (!start || !goal) {
        return {};
    }

    // Минимальные расстояния до узлов
    std::unordered_map<Node*, double> distances;
    // Откуда пришли в узел
    std::unordered_map<Node*, Node*> came_from;
    // Посещённые узлы
    std::unordered_map<Node*, bool> visited;

    // Инициализация расстояний
    for (const auto& node : graph.nodes) { // Используем graph.nodes
        distances[node.get()] = std::numeric_limits<double>::infinity();
    }
    distances[start] = 0.0;

    // Очередь для обработки узлов (по минимальному расстоянию)
    using PQElement = std::pair<double, Node*>;
    std::priority_queue<PQElement, std::vector<PQElement>, std::greater<>> pq;
    pq.emplace(0.0, start);

    while (!pq.empty()) {
        auto [current_distance, current_node] = pq.top();
        pq.pop();

        if (visited[current_node]) {
            continue;
        }
        visited[current_node] = true;

        // Если текущий узел — цель, формируем путь
        if (current_node == goal) {
            std::vector<Node*> path;
            for (Node* at = goal; at != nullptr; at = came_from[at]) {
                path.push_back(at);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        // Обновление расстояний для соседей
        for (const auto& edge : current_node->edges) {
            Node* neighbor = edge.first;
            double weight = edge.second;

            double new_distance = current_distance + weight;
            if (new_distance < distances[neighbor]) {
                distances[neighbor] = new_distance;
                came_from[neighbor] = current_node;
                pq.emplace(new_distance, neighbor);
            }
        }
    }

    return {}; // Путь не найден
}
