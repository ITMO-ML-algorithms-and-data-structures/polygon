#include <iostream>
#include <chrono>
#include "algorithms.h"
#include "graph.h"

int main() {
    Graph graph;
    graph.readFromFile("../spb_graph.txt");

    // Исходные координаты
    constexpr double start_lat = 59.846244;
    constexpr double start_lon = 30.322381;
    constexpr double goal_lat = 59.957028;
    constexpr double goal_lon = 30.310033;

    Node* start_node = graph.findClosestNode(start_lat, start_lon);
    Node* goal_node = graph.findClosestNode(goal_lat, goal_lon);

    if (!start_node || !goal_node) {
        std::cerr << "Ошибка: начальная или конечная вершина не найдена." << std::endl;
        return 1;
    }

    // BFS
    std::cout << "\nРезультаты BFS:" << std::endl;
    auto start_time = std::chrono::high_resolution_clock::now();  // Запись времени начала
    const std::vector<Node*> bfs_path = bfs(start_node, goal_node);
    auto end_time = std::chrono::high_resolution_clock::now();  // Запись времени окончания
    graph.printPath(bfs_path);
    auto bfs_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);  // Разница времени
    std::cout << "Время выполнения BFS: " << bfs_duration.count() << " мс" << std::endl;

    // DFS
    std::cout << "\nРезультаты DFS:" << std::endl;
    start_time = std::chrono::high_resolution_clock::now();
    const std::vector<Node*> dfs_path = dfs(start_node, goal_node);
    end_time = std::chrono::high_resolution_clock::now();
    graph.printPath(dfs_path);
    auto dfs_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    std::cout << "Время выполнения DFS: " << dfs_duration.count() << " мс" << std::endl;

    // Dijkstra
    std::cout << "\nРезультаты Dijkstra:" << std::endl;
    start_time = std::chrono::high_resolution_clock::now();
    const std::vector<Node*> dijkstra_path = dijkstra(graph, start_node, goal_node);
    end_time = std::chrono::high_resolution_clock::now();
    graph.printPath(dijkstra_path);
    auto dijkstra_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    std::cout << "Время выполнения Dijkstra: " << dijkstra_duration.count() << " мс" << std::endl;

    // A*
    std::cout << "\nРезультаты A*:" << std::endl;
    start_time = std::chrono::high_resolution_clock::now();
    const std::vector<Node*> a_star_path = aStar(graph, start_node, goal_node);
    end_time = std::chrono::high_resolution_clock::now();
    graph.printPath(a_star_path);
    auto a_star_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    std::cout << "Время выполнения A*: " << a_star_duration.count() << " мс" << std::endl;

    return 0;
}
