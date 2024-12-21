#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <unordered_map>
#include <memory>

struct Node {
    double lon, lat;
    std::vector<std::pair<Node*, double>> edges; // список рёбер: указатель на узел и вес
};

struct Graph {
    std::vector<std::unique_ptr<Node>> nodes; // узлы графа
    std::unordered_map<std::string, Node*> node_map; // карта для быстрого доступа к узлам

    // Добавление узла в граф
    Node* addNode(double lon, double lat);

    // Получение узла по координатам (или nullptr, если узел не найден)
    Node* getNode(double lon, double lat);

    // Чтение графа из файла
    void readFromFile(const std::string& filename);

    // Поиск ближайшего узла
    Node* findClosestNode(double lat, double lon) const;

    // Функция для вывода графа
    void printGraph() const;

    // Функция для вывода пути в графе
    void printPath(const std::vector<Node *> &path);
};

#endif //GRAPH_H
