#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <queue>
#include <stack>
#include <set>
#include <map>
#include <limits>
#include <unordered_set>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <cstdio>

using std::vector;

struct Edge {
    std::pair<long double, long double> destination; // 16+16 = 32 байт
    long double weight; // 16 байт
};

struct Node {
    std::pair<long double, long double> coords; // 16+16 = 32 байт
    vector<Edge> edges; //24+d*(32+16) = 24+48*d байт, где d - количество ребер
};

class Graph {
    // Хэш-функция для std::pair
    struct pair_hash {
        template <class T1, class T2>
        std::size_t operator()(const std::pair<T1, T2>& p) const {
            auto hash1 = std::hash<T1>{}(p.first);
            auto hash2 = std::hash<T2>{}(p.second);
            return hash1 ^ (hash2 << 1); // Комбинация хэшей
        }
    };        

    std::unordered_map<std::pair<long double, long double>, Node, pair_hash> nodes;

public:
    void AddNode(long double lon, long double lat) {
        std::pair<long double, long double> coords = {lon, lat};
        if (nodes.find(coords) == nodes.end()) 
            nodes[coords] = Node{coords, {}};
    }

    void AddEdge(long double lon1, long double lat1, long double lon2, long double lat2, double weight) {
        std::pair<long double, long double> from = {lon1, lat1};
        std::pair<long double, long double> to = {lon2, lat2};
    
        // Проверяем и добавляем узлы, если они не существуют
        if (nodes.find(from) == nodes.end()) {
            AddNode(lon1, lat1);
        }
        if (nodes.find(to) == nodes.end()) {
            AddNode(lon2, lat2);
        }
    

        // Добавляем ребра в обе стороны для неориентированного графа
        nodes[from].edges.push_back(Edge{to, weight});
        nodes[to].edges.push_back(Edge{from, weight});  // Обратное ребро
    }
    void PrintGraph() const {
        for (const auto& [key, node] : nodes) {
            std::cout << "Вершина (" << node.coords.first << ", " << node.coords.second << "):\n";
            for (const auto& edge : node.edges) {
                std::cout << "  -> (" << edge.destination.first << ", " << edge.destination.second
                          << ") [вес: " << edge.weight << "]\n";
            }
        }
    }

    void BFS(const std::pair<long double, long double>& start, const std::pair<long double, long double>& goal) {
        // Используется для хранения вершин, которые нужно посетить, работает по принципу FIFO
        std::queue<std::pair<long double, long double>> q; // 32*n байт, где n - количество хранимых вершин, n <= V
        // Хранит предыдущую вершину для каждой посещенной вершины, чтобы восстановить путь после нахождения цели
        std::unordered_map<std::pair<long double, long double>, std::pair<long double, long double>, pair_hash> parent; // Каждая запись: 32 (ключ) + 56+48*d (значение) = 88+48*d байт
        // Отслеживает уже посещенные узлы, чтобы избежать повторного их добавления в очередь
        std::set<std::pair<long double, long double>> visited; // m байт, где 32*m - количество посещенных вершин, m <= V

        q.push(start); // Исходная вершина добавляется в очередь 
        visited.insert(start); // И отмечается как посещенная
        parent[start] = start; // Чтобы не потерять информацию о начале

        while (!q.empty()) { // Пока очередь не пуста
            // Извлекаем вершину node из очереди
            q.pop();
            auto node = q.front(); 

            if (node == goal) { // Если достигли целевой вершины, то прерываем цикл и начинаем восстановление пути
                std::vector<std::pair<long double, long double>> path;
                auto current = goal;

                //Идем по цепочке родителей из словаря parent, начиная с целевой вершины goal, пока не достигнем начальной вершины start
                while (current != start) {
                    path.push_back(current);
                    current = parent[current];
                }

                //Записываем путь в вектор path и переворачиваем его (потому что восстановление идет от конца к началу)
                path.push_back(start);
                std::reverse(path.begin(), path.end());
                
                // Выводим найденный путь
                std::cout << "Кратчайший путь (BFS):\n";
                for (const auto& p : path) {
                    std::cout << "(" << p.first << ", " << p.second << ") ";
                }
                std::cout << "\n";
                return;
            }

            // Иначе для всех соседних вершин (next), связанных с текущей через ребра
            for (const auto& edge : nodes[node].edges) {
                auto next = edge.destination;
                if (visited.find(next) == visited.end()) { // Если соседняя вершина еще не посещена
                    visited.insert(next); // Помечаем её как посещенную
                    q.push(next); //Добавляем её в очередь
                    parent[next] = node; //Указываем текущую вершину как предшественника для этой соседней вершины
                }
            }
        } 

        // Если путь не найден
        std::cout << "Путь не найден (BFS).\n";

    } // В худшем случае (полный обход графа) выйдет O(V+E), где V - количество вершин, E - количество ребер. 
      //Также если учитывать восстановловление пути и его вывод, то получаем O(V+E+2N), где N - длина кратчайшего пути. 
    
    void DFS(const std::pair<long double, long double>& start, const std::pair<long double, long double>& goal) {
        // Используется для хранения узлов, которые нужно исследовать
        std::stack<std::pair<long double, long double>> s; // 32*n байт, где n - количество хранимых вершин, n <= V
        // Хранит предыдущую вершину для каждой посещенной вершины, чтобы восстановить путь после нахождения цели
        std::unordered_map<std::pair<long double, long double>, std::pair<long double, long double>, pair_hash> parent; // // Каждая запись: 32 (ключ) + 56+48*d (значение) = 88+48*d байт
        // Отслеживает уже посещенные узлы, чтобы избежать повторного их добавления в стек
        std::unordered_set<std::pair<long double, long double>, pair_hash> visited; // m байт, где 32*m - количество посещенных вершин, m <= V
 
        s.push(start); // Исходная вершина добавляется в стек
        visited.insert(start); // И отмечается как посещенная
        parent[start] = start; // Чтобы не потерять информацию о начале

        while (!s.empty()) { // Пока стек не пуст
            // Извлекаем вершину node из стека
            auto node = s.top();
            s.pop();

            if (node == goal) { // Если достигли целевой вершины, то прерываем цикл и начинаем восстановление пути
                std::vector<std::pair<long double, long double>> path;
                auto current = goal;

                //Идем по цепочке родителей из словаря parent, начиная с целевой вершины goal, пока не достигнем начальной вершины start
                while (current != start) {
                    path.push_back(current);
                    current = parent[current];
                }

                //Записываем путь в вектор path и переворачиваем его (потому что восстановление идет от конца к началу)
                path.push_back(start);
                std::reverse(path.begin(), path.end());

                // Выводим найденный путь
                std::cout << "Кратчайший путь (DFS):\n";
                for (const auto& p : path) {
                    std::cout << "(" << p.first << ", " << p.second << ") ";
                }
                std::cout << "\n";
                return;
            }

            // Иначе для всех соседних вершин (next), связанных с текущей через ребра
            for (const auto& edge : nodes[node].edges) {
                auto next = edge.destination;
                if (visited.find(next) == visited.end()) { // Если соседняя вершина еще не посещена
                    visited.insert(next); // Помечаем её как посещенную
                    s.push(next); //Добавляем её в очередь
                    parent[next] = node; //Указываем текущую вершину как предшественника для этой соседней вершины
                }
            }
        }

        std::cout << "Путь не найден (DFS).\n";

    } // В худшем случае (полный обход графа) выйдет O(V+E), где V - количество вершин, E - количество ребер. 
      //Также если учитывать восстановловление пути и его вывод, то получаем O(V+E+2N), где N - длина кратчайшего пути. 

    void Dijkstra(const std::pair<long double, long double>& start, const std::pair<long double, long double>& goal) {
        // Приоритетная очередь для обработки вершин по минимальному расстоянию
        using P = std::pair<long double, std::pair<long double, long double>>; // (distance, node)
        std::priority_queue<P, vector<P>, std::greater<P>> pq; // 48+n байт, где n - количество хранимых вершин, n <= V
        // Хранит минимальные известные расстояния от начального узла до каждого узла.
        std::unordered_map<std::pair<long double, long double>, long double, pair_hash> dist; // 48+m байт, где m - количество хранимых вершин, m <= V
        // Для каждого узла хранит его "родителя", то есть узел, из которого был достигнут текущий узел.
        std::unordered_map<std::pair<long double, long double>, std::pair<long double, long double>, pair_hash> parent; // 64*k байт, где k - количество хранимых вершин, k <= V

        // Инициализация расстояний до всех вершин бесконечностью, кроме старта
        for (const auto& [coords, node] : nodes) {
            dist[coords] = std::numeric_limits<long double>::infinity();
        }
        dist[start] = 0; 
        pq.push({0, start}); // Начальная очередь содержит только стартовый узел с нулевой стоимостью

        while (!pq.empty()) { // Пока очередь с приоритетом не пуста
            // // Извлекается узел с наименьшим текущим расстоянием
            auto [current_dist, node] = pq.top(); 
            pq.pop();

            if (node == goal) { // // Если достигли целевой вершины, то прерываем цикл и начинаем восстановление пути
                std::vector<std::pair<long double, long double>> path;
                auto current = goal;

                // //Идем по цепочке родителей из словаря parent, начиная с целевой вершины goal, пока не достигнем начальной вершины start
                while (current != start) {
                    path.push_back(current);
                    current = parent[current];
                }

                // Записываем путь в вектор path и переворачиваем его (потому что восстановление идет от конца к началу)
                path.push_back(start);
                std::reverse(path.begin(), path.end());

                // Выводим найденный путь
                std::cout << "Кратчайший путь (Dijkstra):\n";
                for (const auto& p : path) {
                    std::cout << "(" << p.first << ", " << p.second << ") ";
                }
                std::cout << "\n";
                return;
            }

            // Перебор рёбер для всех соседей
            for (const auto& edge : nodes[node].edges) {
                auto next = edge.destination;
                long double new_dist = current_dist + edge.weight; // Считаем новое расстояние

                // Если оно меньше предыдущего, то оставляем новое
                if (new_dist < dist[next]) { 
                    dist[next] = new_dist;
                    pq.push({new_dist, next});
                    parent[next] = node;
                }
            }
        }

        // Если путь не найден
        std::cout << "Путь не найден (Dijkstra).\n";

    } // В худшем случае (полный обход графа) выйдет O((V+E)logV), логарифм появляется из-за очереди с приоритетом, где V - количество вершин, E - количество ребер. 
      // Также если учитывать восстановловление пути, его вывод и инициализацию массива расстояний, то получаем O((V+E)logV+2N+V), где N - длина кратчайшего пути

    void AStar(const std::pair<long double, long double>& start, const std::pair<long double, long double>& goal) {
        // Очередь с приоритетом для выбора вершины с наименьшей оценкой f(n)
        auto compare = [](const std::pair<std::pair<long double, long double>, long double>& p1,
                          const std::pair<std::pair<long double, long double>, long double>& p2) {
            return p1.second > p2.second; // Сортировка по стоимости f(n)
        };
        std::priority_queue<std::pair<std::pair<long double, long double>, long double>, 
                       vector<std::pair<std::pair<long double, long double>, long double>>, 
                       decltype(compare)> openList(compare);

        // Храним стоимости пути (g) и оценку f(n) для каждой вершины
        std::unordered_map<std::pair<long double, long double>, long double, pair_hash> g;
        std::unordered_map<std::pair<long double, long double>, long double, pair_hash> f;
        std::unordered_map<std::pair<long double, long double>, std::pair<long double, long double>, pair_hash> parent;
        std::unordered_set<std::pair<long double, long double>, pair_hash> closedList;

        // Инициализация
        g[start] = 0;
        f[start] = g[start] + CalculateDistance(start, goal);
        openList.push({start, f[start]});
        parent[start] = start;

        while (!openList.empty()) { // Пока очередь не пуста
            // извлекаем вершину с наименьшей функцией f(n) из очереди
            auto current = openList.top().first;
            openList.pop();

            if (current == goal) { // Если эта вершина — целевая, то мы нашли кратчайший путь, восстанавливаем его
                // Восстановление пути
                std::vector<std::pair<long double, long double>> path;
                auto node = goal;
                while (node != start) {
                    path.push_back(node);
                    node = parent[node];
                }
                path.push_back(start);
                std::reverse(path.begin(), path.end());

                std::cout << "Кратчайший путь (A*):\n";
                for (const auto& p : path) {
                    std::cout << "(" << p.first << ", " << p.second << ") ";
                }
                std::cout << "\n";
                return;
            }

            closedList.insert(current);

            // Перебираем все рёбра, исходящие из текущей вершины
            for (const auto& edge : nodes[current].edges) {
                if (closedList.find(edge.destination) != closedList.end()) {
                    continue; // Пропускаем уже посещённые вершины
                }

                long double tentative_g = g[current] + edge.weight;

                // Если новая стоимость пути меньше известной, обновляем информацию
                if (g.find(edge.destination) == g.end() || tentative_g < g[edge.destination]) {
                    g[edge.destination] = tentative_g;
                    f[edge.destination] = g[edge.destination] + CalculateDistance(edge.destination, goal);
                    openList.push({edge.destination, f[edge.destination]});
                    parent[edge.destination] = current;
                }
            }
        }

        // Если путь не найден
        std::cout << "Путь не найден (A*).\n";

    } // В худшем случае (полный обход графа) выйдет O((V+E)logV), логарифм появляется из-за очереди с приоритетом, где V - количество вершин, E - количество ребер. 
      // Также если учитывать восстановловление пути, его вывод, то получаем O((V+E)logV+2N), где N - длина кратчайшего пути

    std::pair<long double, long double> FindNearestCoordinates(long double lon, long double lat) {
        std::pair<long double, long double> target = {lon, lat};
        long double min_distance = std::numeric_limits<long double>::max();
        std::pair<long double, long double> nearest_coords;

        // Перебор всех узлов графа
        for (const auto& [coords, node] : nodes) {
            long double distance = CalculateDistance(target, coords);
            if (distance < min_distance) {
                min_distance = distance;
                nearest_coords = coords;
            }
        }
        
        return nearest_coords;  // Возвращаем координаты ближайшего узла
    }

private:
    // Вычисление евклидова расстояния между двумя точками
    long double CalculateDistance(const std::pair<long double, long double>& p1, const std::pair<long double, long double>& p2) {
        return std::sqrt(std::pow(p1.first - p2.first, 2) + std::pow(p1.second - p2.second, 2));
    }
};


void ParseGraph(const std::string& filePath, Graph& graph) {
    std::ifstream file(filePath);
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string nodePart, edgesPart;

        // Разделяем узел и ребра
        std::getline(ss, nodePart, ':');
        std::getline(ss, edgesPart);

        // Парсим координаты узла
        long double lon1, lat1;
        std::sscanf(nodePart.c_str(), "%Lf,%Lf", &lon1, &lat1);

        // Добавляем узел в граф
        graph.AddNode(lon1, lat1);

        // Парсим ребра
        std::stringstream edgesStream(edgesPart);
        std::string edge;

        while (std::getline(edgesStream, edge, ';')) {
            long double lon2, lat2, weight;
            int n = std::sscanf(edge.c_str(), "%Lf,%Lf,%Lf", &lon2, &lat2, &weight);

            if (n == 3) {
                // Добавляем ребро
                graph.AddEdge(lon1, lat1, lon2, lat2, weight);
            } else {
                std::cerr << "Ошибка при парсинге ребра: " << edge << "\n";
            }
        }
    }
}


int main() {
    Graph graph;
    ParseGraph("spb_graph.txt", graph);
    std::pair<long double, long double> vyazma = graph.FindNearestCoordinates(30.300419, 59.970801);
    std::pair<long double, long double> kronva = graph.FindNearestCoordinates(30.322996, 59.954812);
    std::pair<long double, long double> lomo = graph.FindNearestCoordinates(30.337795, 59.926835);
    std::pair<long double, long double> birzha = graph.FindNearestCoordinates(30.295483, 59.944077);

    freopen("nul", "w", stdout);
    auto start1 = std::chrono::high_resolution_clock::now();
    graph.BFS(vyazma, kronva);
    auto end1 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration1 = end1 - start1;
    std::cout << "BFS vyazma-kronva: " << duration1.count() << " seconds" << std::endl;

    freopen("nul", "w", stdout);
    auto start2 = std::chrono::high_resolution_clock::now();
    graph.BFS(vyazma, lomo);
    auto end2 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration2 = end2 - start2;
    std::cout << "BFS vyazma-lomo: " << duration2.count() << " seconds" << std::endl;

    freopen("nul", "w", stdout);
    auto start3 = std::chrono::high_resolution_clock::now();
    graph.BFS(vyazma, birzha);
    auto end3 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration3 = end3 - start3;
    std::cout << "BFS vyazma-birzha: " << duration3.count() << " seconds" << std::endl << std::endl;

    freopen("nul", "w", stdout);
    auto start4 = std::chrono::high_resolution_clock::now();
    graph.DFS(vyazma, kronva);
    auto end4 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration4 = end4 - start4;
    std::cout << "DFS vyazma-kronva: " << duration4.count() << " seconds" << std::endl;

    freopen("nul", "w", stdout);
    auto start5 = std::chrono::high_resolution_clock::now();
    graph.DFS(vyazma, lomo);
    auto end5 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration5 = end5 - start5;
    std::cout << "DFS vyazma-lomo: " << duration5.count() << " seconds" << std::endl;

    freopen("nul", "w", stdout);
    auto start6 = std::chrono::high_resolution_clock::now();
    graph.DFS(vyazma, birzha);
    auto end6 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration6 = end6 - start6;
    std::cout << "DFS vyazma-birzha: " << duration6.count() << " seconds" << std::endl << std::endl;

    freopen("nul", "w", stdout);
    auto start7 = std::chrono::high_resolution_clock::now();
    graph.Dijkstra(vyazma, kronva);
    auto end7 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration7 = end7 - start7;
    std::cout << "Dijkstra vyazma-kronva: " << duration7.count() << " seconds" << std::endl;

    freopen("nul", "w", stdout);
    auto start8 = std::chrono::high_resolution_clock::now();
    graph.Dijkstra(vyazma, lomo);
    auto end8 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration8 = end8 - start8;
    std::cout << "Dijkstra vyazma-lomo: " << duration8.count() << " seconds" << std::endl;

    freopen("nul", "w", stdout);
    auto start9 = std::chrono::high_resolution_clock::now();
    graph.Dijkstra(vyazma, birzha);
    auto end9 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration9 = end9 - start9;
    std::cout << "Dijkstra vyazma-birzha: " << duration9.count() << " seconds" << std::endl << std::endl;

    freopen("nul", "w", stdout);
    auto start10 = std::chrono::high_resolution_clock::now();
    graph.AStar(vyazma, kronva);
    auto end10 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration10 = end10 - start10;
    std::cout << "AStar vyazma-kronva: " << duration10.count() << " seconds" << std::endl;

    freopen("nul", "w", stdout);
    auto start11 = std::chrono::high_resolution_clock::now();
    graph.AStar(vyazma, lomo);
    auto end11 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration11 = end11 - start11;
    std::cout << "AStar vyazma-lomo: " << duration11.count() << " seconds" << std::endl;

    freopen("nul", "w", stdout);
    auto start12 = std::chrono::high_resolution_clock::now();
    graph.AStar(vyazma, birzha);
    auto end12 = std::chrono::high_resolution_clock::now();
    freopen("CON", "w", stdout);
    std::chrono::duration<double> duration12 = end12 - start12;
    std::cout << "AStar vyazma-birzha: " << duration12.count() << " seconds" << std::endl << std::endl;
}

