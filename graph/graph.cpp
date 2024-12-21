#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <cmath>
#include <limits>
#include "graph.h"
#include <iomanip>

Node* Graph::addNode(double lon, double lat) {
    auto node = std::make_unique<Node>(Node{lon, lat});
    Node* node_ptr = node.get();
    nodes.push_back(std::move(node));

    std::ostringstream key_stream;
    key_stream << std::fixed << std::setprecision(10) << lon << "," << lat;
    std::string key = key_stream.str();

    node_map[key] = node_ptr;
    return node_ptr;
}

Node* Graph::getNode(double lon, double lat) {
    std::ostringstream key_stream;
    key_stream << std::fixed << std::setprecision(10) << lon << "," << lat;
    std::string key = key_stream.str();

    if (node_map.find(key) != node_map.end()) {
        return node_map[key];
    }
    return nullptr;
}

void Graph::readFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream line_stream(line);
        std::string parent_data, edges_data;

        // Получаем родительский узел
        if (std::getline(line_stream, parent_data, ':')) {
            double lon1, lat1;
            std::replace(parent_data.begin(), parent_data.end(), ',', ' ');
            std::istringstream parent_stream(parent_data);
            if (!(parent_stream >> lon1 >> lat1)) {
                std::cerr << "Ошибка парсинга координат родительского узла: " << parent_data << std::endl;
                continue;
            }

            Node* parent_node = getNode(lon1, lat1);
            if (!parent_node) {
                parent_node = addNode(lon1, lat1);
            }

            // Получаем дочерние узлы и рёбра
            while (std::getline(line_stream, edges_data, ';')) {
                double lon2, lat2, weight;
                std::replace(edges_data.begin(), edges_data.end(), ',', ' ');
                std::istringstream edge_stream(edges_data);
                if (!(edge_stream >> lon2 >> lat2 >> weight)) {
                    std::cerr << "Ошибка парсинга данных ребра: " << edges_data << std::endl;
                    continue;
                }

                Node* child_node = getNode(lon2, lat2);
                if (!child_node) {
                    child_node = addNode(lon2, lat2);
                }

                // Добавляем ребро в обоих направлениях (для неориентированного графа)
                parent_node->edges.emplace_back(child_node, weight);
                child_node->edges.emplace_back(parent_node, weight);
            }
        }
    }

    file.close();
}


void Graph::printGraph() const {
    for (const auto& node : nodes) {
        std::cout << "Узел: (" << node->lon << ", " << node->lat << ")\n";
        for (const auto& edge : node->edges) {
            std::cout << "  Ребро -> (" << edge.first->lon << ", " << edge.first->lat << ") с весом " << edge.second << "\n";
        }
    }
}

void Graph::printPath(const std::vector<Node*>& path) {
    if (path.empty()) {
        std::cout << "Путь не найден.\n";
        return;
    }

    double total_length = 0.0;
    std::cout << "Путь:" << std::endl;
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << "(" << path[i]->lat << ", " << path[i]->lon << ")";
        if (i < path.size() - 1) {
            std::cout << " -> ";
            // Поиск длины ребра между текущим и следующим узлом
            for (const auto& edge : path[i]->edges) {
                if (edge.first == path[i + 1]) {
                    total_length += edge.second;
                    break;
                }
            }
        }
    }
    std::cout << "\nОбщая длина пути: " << total_length << std::endl;
}


Node* Graph::findClosestNode(double lat, double lon) const {
    double minDistance = std::numeric_limits<double>::max();
    Node* closestNode = nullptr;

    for (const auto& node : nodes) {
        double distance = std::sqrt(std::pow(node->lat - lat, 2) + std::pow(node->lon - lon, 2));
        if (distance < minDistance) {
            closestNode = node.get();
            minDistance = distance;
        }
    }

    return closestNode;
}
