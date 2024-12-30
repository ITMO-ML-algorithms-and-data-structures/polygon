#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <stack>
#include <queue>
#include <cmath>
#include <algorithm>
#include <set>
#include <chrono>
#include <cassert>


using namespace std;
using namespace chrono;

// one element weight - 16 + k*10 bytes/ k - count neighbors
struct Node {
    double node_x, node_y;

    vector<pair<Node*, double>> neighbors;

    Node(double node_x, double node_y) : node_x(node_x), node_y(node_y){}

};

struct PairHash {
    template <class T1, class T2>
    size_t operator()(const pair<T1, T2>& p) const {
        auto h1 = hash<T1>{}(p.first);
        auto h2 = hash<T2>{}(p.second);
        return h1 ^ (h2 << 1);
    }
};


class Graph {
private:
    unordered_map<pair<double, double>, Node*, PairHash> nodes; // Хэш-таблица для хранения узлов графа

public:
    ~Graph() {
        // Удаляем все узлы, освобождая память
        for (auto& [key, node] : nodes) {
            delete node;
        }
    }

    // Добавление узла, если он отсутствует
    // Временная сложность: O(1), так как используется хэш-таблица
    // Память: O(1) для хранения нового узла, если он добавляется
    Node* addNode(double node_x, double node_y) {
        pair<double, double> coord = {node_x, node_y};
        if (nodes.find(coord) == nodes.end()) {
            nodes[coord] = new Node(node_x, node_y); // Создаем новый узел
        }
        return nodes[coord];
    }

    // Добавление ребра между узлами
    // Временная сложность: O(1), так как вызовы addNode и добавление в список соседей имеют O(1)
    // Память: O(1) для хранения нового ребра
    void addEdge(double node_x1, double node_y1, double node_x2, double node_y2, double weight) {
        Node* node1 = addNode(node_x1, node_y1); // Добавляем первый узел, если его нет
        Node* node2 = addNode(node_x2, node_y2); // Добавляем второй узел, если его нет
        node1->neighbors.emplace_back(node2, weight); // Добавляем соседа
    }

    // Поиск узла по координатам
    // Временная сложность: O(1), так как используется хэш-таблица
    // Память: O(1), так как ничего нового не создается
    Node* getNode(double node_x, double node_y) {
        pair<double, double> coord = {node_x, node_y};
        if (nodes.find(coord) != nodes.end()) {
            return nodes[coord]; // Возвращаем узел, если он найден
        }
        return nullptr; // Если узел не найден, возвращаем nullptr
    }

    // Поиск ближайшего узла
    // Временная сложность: O(n), где n — количество узлов в графе
    // Память: O(1), так как используются только временные переменные
    Node* find_closet_node(double x, double y) {
        double min_d = numeric_limits<double>::max(); // Минимальная дистанция
        Node* node_f = nullptr; // Указатель на ближайший узел

        for (const auto& node : nodes) {
            double d = sqrt(pow(node.second->node_x - x, 2) + pow(node.second->node_y - y, 2)); // Вычисляем дистанцию
            if (d < min_d) {
                node_f = node.second; // Обновляем ближайший узел
                min_d = d; // Обновляем минимальную дистанцию
            }
        }
        return node_f; // Возвращаем ближайший узел
    }
};

// Чтение графа из файла
// Временная сложность: O(E), где E — количество рёбер в файле
// Память: O(V + E), где V — количество узлов, E — количество рёбер
Graph readingGraphFromFile(const string& filename) {
    Graph graph;
    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Reading ERROR: cannot open file '" << filename << "'" << endl;
        fin.close();
        return graph;
    }

    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        string nodeData, neighbors;
        getline(ss, nodeData, ':');

        double node_x1, node_y1;
        char comma;
        stringstream nodeStream(nodeData);
        nodeStream >> node_x1 >> comma >> node_y1;

        while (getline(ss, neighbors, ';')) {
            double node_x2, node_y2, weight;
            stringstream neighborStream(neighbors);
            neighborStream >> node_x2 >> comma >> node_y2 >> comma >> weight;

            graph.addEdge(node_x1, node_y1, node_x2, node_y2, weight); // Добавляем ребро
        }
    }

    fin.close(); // Закрываем файл
    return graph;
}

// Генерация случайного графа
// Временная сложность: O(V + E), где V — количество узлов, E — количество рёбер
// Память: O(V + E)
Graph generateGraph(int numNodes) {
    Graph graph;
    vector<Node*> allNodes;

    for (int i = 0; i < numNodes; ++i) {
        double x = rand() % 100; // Случайная координата x
        double y = rand() % 100; // Случайная координата y
        allNodes.push_back(graph.addNode(x, y)); // Добавляем узел
    }

    for (int i = 0; i < numNodes; ++i) {
        int numEdges = rand() % 5 + 1; // Случайное количество рёбер (от 1 до 5)
        for (int j = 0; j < numEdges; ++j) {
            int neighborIndex = rand() % numNodes; // Соседний узел
            double weight = sqrt(pow(allNodes[i]->node_x - allNodes[neighborIndex]->node_x, 2) +
                                 pow(allNodes[i]->node_y - allNodes[neighborIndex]->node_y, 2)); // Вес ребра
            graph.addEdge(allNodes[i]->node_x, allNodes[i]->node_y,
                          allNodes[neighborIndex]->node_x, allNodes[neighborIndex]->node_y, weight); // Добавляем ребро
        }
    }
    return graph;
}


pair<vector<Node*>, double> DFS_ShortestPath(Node* start, Node* goal) {
    // Временная сложность: O(V + E), где V — количество узлов, E — количество рёбер
    // Память: O(V), так как используется стек для хранения узлов
    if (!start || !goal) {
        return {{}, 0.0};
    }

    unordered_map<Node*, bool> visited;
    unordered_map<Node*, Node*> cameFrom;
    unordered_map<Node*, double> distance;
    stack<Node*> stack;

    stack.push(start);
    distance[start] = 0.0;

    while (!stack.empty()) {
        Node* current = stack.top();
        stack.pop();

        if (visited[current]) continue;
        visited[current] = true;

        if (current == goal) break;

        for (const auto& edge : current->neighbors) {
            Node* neighbor = edge.first;
            double edgeWeight = edge.second;
            double newDist = distance[current] + edgeWeight;

            if (!visited[neighbor] && (distance.find(neighbor) == distance.end() || newDist < distance[neighbor])) {
                distance[neighbor] = newDist;
                cameFrom[neighbor] = current;
                stack.push(neighbor);
            }
        }
    }

    if (distance.find(goal) == distance.end()) {
        return {{}, 0.0};
    }

    vector<Node*> path;
    double totalWeight = distance[goal];

    for (Node* at = goal; at != nullptr; at = cameFrom[at]) {
        path.push_back(at);
    }

    reverse(path.begin(), path.end());
    return {path, totalWeight};
}

// it's DFS, but we change stack to queue -> change direction
pair<vector<Node*>, double> BFS_ShortestPath(Node* start, Node* goal) {
    // Временная сложность: O(V + E), так как мы обходим каждый узел и ребро
    // Память: O(V), так как используется очередь для хранения узлов

    if (!start || !goal) {
        return {{}, 0.0}; // exception if start or goal Node is empty
    }

    unordered_map<Node*, bool> visited; // nodes that we visited
    unordered_map<Node*, Node*> cameFrom; // it's need to restore the path
    unordered_map<Node*, double> distance; // get distance greedy
    queue<pair<Node*, double>> queue;

    queue.emplace(start, 0.0);
    distance[start] = 0.0;

    while (!queue.empty()) {
        auto [current, currDist] = queue.front();
        queue.pop();

        if (visited[current]) {
            continue;
        }

        visited[current] = true;

        if (current == goal) {
            break;
        }

        for (const auto& edge : current->neighbors) {
            Node* neighbor = edge.first;
            double edgeWeight = edge.second;

            double newDist = currDist + edgeWeight;
            // greedy distance
            if (!visited[neighbor] && (distance.find(neighbor) == distance.end() || newDist < distance[neighbor])) {
                distance[neighbor] = newDist;
                cameFrom[neighbor] = current;
                queue.emplace(neighbor, newDist);
            }
        }
    }

    if (!visited[goal]) {
        return {{}, 0.0}; // if we didn't find path
    }

    vector<Node*> path;
    double totalWeight = 0.0;
    for (Node* at = goal; at != nullptr; at = cameFrom[at]) {
        if (cameFrom[at]) {
            for (const auto& edge : cameFrom[at]->neighbors) {
                if (edge.first == at) {
                    totalWeight += edge.second;
                    break;
                }
            }
        }
        path.push_back(at);
    }
    reverse(path.begin(), path.end());
    return {path, distance[goal]};
}

pair<vector<Node*>, double> Dijkstra(Node* start, Node* goal) {
    // Временная сложность: O((V + E) log V), благодаря использованию приоритетной очереди
    // Память: O(V), для хранения расстояний и приоритетной очереди
    if (!start || !goal) {
        return {{}, 0.0}; // exeption if start or goal Node is empty
    }

    unordered_map<Node*, double> distance;
    unordered_map<Node*, Node*> cameFrom;
    std::priority_queue< std::pair<double, Node*>, vector< std::pair<double, Node*> >, std::greater< > > pq;

    distance[start] = 0.0;
    pq.emplace(0.0, start);

    while (!pq.empty()){
        std::pair<double, Node*> current = pq.top(); pq.pop();
        if (current.second == goal){
            break;
        }

        for (auto neighbor : current.second->neighbors){
            double newDistance = distance[current.second] + neighbor.second;
            if (distance.find(neighbor.first) == distance.end() || newDistance< distance[neighbor.first]){
                distance[neighbor.first] = newDistance;
                cameFrom[neighbor.first] = current.second;
                pq.emplace(newDistance, neighbor.first);
            }
        }

    }

    if (distance.find(goal) == distance.end()) {
        return {{}, 0.0};
    }
    vector<Node*> path;
    double totalWeight = distance[goal];
    for (Node* at = goal; at != nullptr; at = cameFrom[at]) {
        path.push_back(at);
    }
    reverse(path.begin(), path.end());
    return {path, totalWeight};

}


pair<vector<Node*>, double> heuristicFunction(Node* start, Node* goal) {
    // Временная сложность: O((V + E) log V), аналогично Dijkstra - о теоретически более оптимизировано 
    // Память: O(V), для хранения эвристик и пути
    if (!start || !goal) {
        return {{}, 0.0};
    }

    auto heuristic = [](Node* a, Node* b) {
        return sqrt(pow(a->node_x - b->node_x, 2) + pow(a->node_y - b->node_y, 2));
    };

    unordered_map<Node*, double> gScore;
    unordered_map<Node*, double> fScore;
    unordered_map<Node*, Node*> cameFrom;
    priority_queue<pair<double, Node*>, vector<pair<double, Node*>>, greater<>> pq;

    gScore[start] = 0.0;
    fScore[start] = heuristic(start, goal); // эвристика для старта
    pq.emplace(fScore[start], start);

    while (!pq.empty()) {
        auto [currentF, current] = pq.top();
        pq.pop();

        if (current == goal) {
            break;
        }

        for (const auto& edge : current->neighbors) {
            Node* neighbor = edge.first;
            double edgeWeight = edge.second;

            double tentativeGScore = gScore[current] + edgeWeight;

            if (gScore.find(neighbor) == gScore.end() || tentativeGScore < gScore[neighbor]) {
                gScore[neighbor] = tentativeGScore;
                fScore[neighbor] = tentativeGScore + heuristic(neighbor, goal); // эвристика для соседа
                cameFrom[neighbor] = current;
                pq.emplace(fScore[neighbor], neighbor);
            }
        }
    }

    if (gScore.find(goal) == gScore.end()) {
        return {{}, 0.0};
    }

    vector<Node*> path;
    double totalWeight = gScore[goal];
    for (Node* at = goal; at != nullptr; at = cameFrom[at]) {
        path.push_back(at);
    }
    reverse(path.begin(), path.end());
    return {path, totalWeight};
}


// Функция для выполнения всех тестов
void testing() {
    // Простой тест с графом, где все алгоритмы должны найти путь
    Graph graph;
    graph.addEdge(0.0, 0.0, 1.0, 1.0, 1.0);  // edge 1 -> 2
    graph.addEdge(1.0, 1.0, 2.0, 2.0, 1.0);  // edge 2 -> 3
    graph.addEdge(0.0, 0.0, 2.0, 2.0, 2.0);  // direct edge from 1 -> 3

    Node* start = graph.getNode(0.0, 0.0);
    Node* goal = graph.getNode(2.0, 2.0);

    // Test DFS
    auto [dfsPath, dfsWeight] = DFS_ShortestPath(start, goal);
    assert(!dfsPath.empty());
    std::cout << "DFS path found with weight: " << dfsWeight << std::endl;

    // Test BFS
    auto [bfsPath, bfsWeight] = BFS_ShortestPath(start, goal);
    assert(!bfsPath.empty());
    std::cout << "BFS path found with weight: " << bfsWeight << std::endl;

    // Test Dijkstra
    auto [dijkstraPath, dijkstraWeight] = Dijkstra(start, goal);
    assert(!dijkstraPath.empty());
    std::cout << "Dijkstra path found with weight: " << dijkstraWeight << std::endl;

    // Test A*
    auto [aStarPath, aStarWeight] = heuristicFunction(start, goal);
    assert(!aStarPath.empty());
    std::cout << "A* path found with weight: " << aStarWeight << std::endl;

    // Тест с несвязанным графом (путь не существует)
    Graph disconnectedGraph;
    disconnectedGraph.addEdge(0.0, 0.0, 1.0, 1.0, 1.0);
    Node* startDisconnected = disconnectedGraph.getNode(0.0, 0.0);
    Node* goalDisconnected = disconnectedGraph.getNode(2.0, 2.0);

    auto [dfsPathDisconnected, dfsWeightDisconnected] = DFS_ShortestPath(startDisconnected, goalDisconnected);
    assert(dfsPathDisconnected.empty()); // Путь не должен быть найден
    std::cout << "DFS: No path found in disconnected graph." << std::endl;

    auto [bfsPathDisconnected, bfsWeightDisconnected] = BFS_ShortestPath(startDisconnected, goalDisconnected);
    assert(bfsPathDisconnected.empty()); // Путь не должен быть найден
    std::cout << "BFS: No path found in disconnected graph." << std::endl;

    auto [dijkstraPathDisconnected, dijkstraWeightDisconnected] = Dijkstra(startDisconnected, goalDisconnected);
    assert(dijkstraPathDisconnected.empty()); // Путь не должен быть найден
    std::cout << "Dijkstra: No path found in disconnected graph." << std::endl;

    auto [aStarPathDisconnected, aStarWeightDisconnected] = heuristicFunction(startDisconnected, goalDisconnected);
    assert(aStarPathDisconnected.empty()); // Путь не должен быть найден
    std::cout << "A*: No path found in disconnected graph." << std::endl;

    // Тест с графом, где несколько путей имеют одинаковую длину
    Graph graphWithMultiplePaths;
    graphWithMultiplePaths.addEdge(0.0, 0.0, 1.0, 1.0, 1.0);
    graphWithMultiplePaths.addEdge(0.0, 0.0, 2.0, 2.0, 1.0);
    graphWithMultiplePaths.addEdge(1.0, 1.0, 2.0, 2.0, 1.0);

    Node* startMultiplePaths = graphWithMultiplePaths.getNode(0.0, 0.0);
    Node* goalMultiplePaths = graphWithMultiplePaths.getNode(2.0, 2.0);

    auto [dfsPathMultiplePaths, dfsWeightMultiplePaths] = DFS_ShortestPath(startMultiplePaths, goalMultiplePaths);
    assert(!dfsPathMultiplePaths.empty());
    std::cout << "DFS path (multiple paths) found with weight: " << dfsWeightMultiplePaths << std::endl;

    auto [bfsPathMultiplePaths, bfsWeightMultiplePaths] = BFS_ShortestPath(startMultiplePaths, goalMultiplePaths);
    assert(!bfsPathMultiplePaths.empty());
    std::cout << "BFS path (multiple paths) found with weight: " << bfsWeightMultiplePaths << std::endl;

    auto [dijkstraPathMultiplePaths, dijkstraWeightMultiplePaths] = Dijkstra(startMultiplePaths, goalMultiplePaths);
    assert(!dijkstraPathMultiplePaths.empty());
    std::cout << "Dijkstra path (multiple paths) found with weight: " << dijkstraWeightMultiplePaths << std::endl;

    auto [aStarPathMultiplePaths, aStarWeightMultiplePaths] = heuristicFunction(startMultiplePaths, goalMultiplePaths);
    assert(!aStarPathMultiplePaths.empty());
    std::cout << "A* path (multiple paths) found with weight: " << aStarWeightMultiplePaths << std::endl;

    // Дополнительный тест для измерения времени работы алгоритмов (для более сложных графов)
    Graph largeGraph = generateGraph(1000);
    // Добавить большое количество рёбер для создания большого графа
    // Предположим, что граф содержит 1000 узлов
    Node* startNode = largeGraph.find_closet_node(0.0, 0.0);
    Node* goalNode = largeGraph.find_closet_node(10.0, 10.0);
    auto startTime = high_resolution_clock::now();

    // Запуск алгоритмов для большого графа
    auto [dfsPathLarge, dfsWeightLarge] = DFS_ShortestPath(startNode, goalNode);

    auto endTime = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(endTime - startTime).count();
    std::cout << "DFS execution time: " << duration << " microseconds" << std::endl;
    std::cout << "DFS weight: " << dfsWeightLarge  << std::endl;

    startTime = high_resolution_clock::now();
    auto [bfsPathLarge, bfsWeightLarge] = BFS_ShortestPath(startNode, goalNode);
    endTime = high_resolution_clock::now();
    duration = duration_cast<microseconds>(endTime - startTime).count();
    std::cout << "BFS execution time: " << duration << " microseconds" << std::endl;
    std::cout << "BFS weight: " << bfsWeightLarge  << std::endl;

    startTime = high_resolution_clock::now();
    auto [dijkstraPathLarge, dijkstraWeightLarge] = Dijkstra(startNode, goalNode);
    endTime = high_resolution_clock::now();
    duration = duration_cast<microseconds>(endTime - startTime).count();
    std::cout << "Dijkstra execution time: " << duration << " microseconds" << std::endl;
    std::cout << "Dijkstra weight: " << dijkstraWeightLarge  << std::endl;

    startTime = high_resolution_clock::now();
    auto [aStarPathLarge, aStarWeightLarge] = heuristicFunction(startNode, goalNode);
    endTime = high_resolution_clock::now();
    duration = duration_cast<microseconds>(endTime - startTime).count();
    std::cout << "A* execution time: " << duration << " microseconds" << std::endl;
    std::cout << "A* weight: " << aStarWeightLarge << std::endl;
}


int main(){
    auto testMode = false;
    if (testMode){
        testing();
        return 0;
    }
    string filename = R"(F:\itmo\algo\lab8\spb_graph.txt)";
    double startX = 30.2707577, startY = 59.8744572;
    double goalX = 30.3132204, goalY = 59.9574788;

    Graph graph = readingGraphFromFile(filename);
    Node* start = graph.find_closet_node(startX, startY);
    Node* goal = graph.find_closet_node(goalX , goalY);

//    Node* w = graph.find_closet_node(startX, startY);

    if (!start ) {
        cerr << "EROR: Start lost" << endl;
        return 1;
    }else if (!goal) {
        cerr << "EROR: goal lost" << endl;
        return 1;
    }

    auto starttimedfs = high_resolution_clock::now();

    auto [dfsPath, dfsWeight] = DFS_ShortestPath(start, goal);

    auto endtimedfs = high_resolution_clock::now();

    auto dfsDuration = duration_cast<microseconds>(endtimedfs - starttimedfs).count();

    if (dfsPath.empty()) {
        cout << "not find DFS path" << endl;
    } else {
        cout << "DFS weight: " << dfsWeight << endl;
        cout << "DFS" << " and for: " << dfsDuration << " mls" << endl;
    }

    auto starttimebfs = high_resolution_clock::now();

    auto [bfsPath, bfsWeight] = BFS_ShortestPath(start, goal);

    auto endtimebfs = high_resolution_clock::now();

    auto bfsDuration = duration_cast<microseconds>(endtimebfs - starttimebfs).count();

    if (bfsPath.empty()) {
        cout << "not find BFS path" << endl;
    } else {
        cout << "BFS weight: " << bfsWeight << endl;
        cout << "BFS" << " and for: " << bfsDuration << " mls" << endl;
    }

    auto starttimedijk = high_resolution_clock::now();

    auto [dijkstraPath, dijkstraWeight] = Dijkstra(start, goal);

    auto endtimedijk = high_resolution_clock::now();

    auto dijkDuration = duration_cast<microseconds>(endtimedijk - starttimedijk).count();

    if (dijkstraPath.empty()) {
        cout << "not find Dijkstra path " << endl;
    } else {
        cout << "Dijkstra weight: " << dijkstraWeight << endl;
        cout << "Dijkstra" << " and for: " << dijkDuration << " mls" << endl;
    }

    auto starttimea = high_resolution_clock::now();

    auto [aStarPath, aStarWeight] = heuristicFunction(start, goal);

    auto endtimea = high_resolution_clock::now();

    auto aDuration = duration_cast<microseconds>(endtimea - starttimea).count();

    if (aStarPath.empty()) {
        cout << " not find A* path " << endl;
    } else {
        cout << "A* weight: " << aStarWeight << endl;
        cout << "A*" << " and for: " << aDuration << " mls" << endl;
    }
    return 0;

}
