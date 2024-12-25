#include <iostream>
#include <vector>
#include <map>
#include <fstream>
#include <string>
#include <unordered_set>
#include <ostream> 
#include <cmath>
#include <iomanip> 
#include <unordered_map>
#include <queue> 
#include <limits>  
#include <algorithm>
#include <chrono>




struct Node {
    float x, y;


    Node() : x(0), y(0) {}


    Node(float _x, float _y) : x(_x), y(_y) {}

    bool operator<(const Node& other) const {
        return std::tie(x, y) < std::tie(other.x, other.y);
    }
    
    bool operator==(const Node& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Node& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const Node& node) {
        os << "(" << node.x << ", " << node.y << ")";
        return os;
    }
};

struct NodeHash {
    std::size_t operator()(const Node& node) const {
        std::size_t h1 = std::hash<float>{}(node.x);
        std::size_t h2 = std::hash<float>{}(node.y);
        return h1 ^ (h2 * 31); 
    }
};


Node homeID = Node{30.386275, 59.866767}; 
Node itmoID = Node{30.308108, 59.957239}; 

struct Graph {
    std::map<Node, std::vector<std::pair<Node, float>>> adj;

    void addEdge(const Node& u, const Node& v, float weight) {
        adj[u].push_back({v, weight}); 
        adj[v].push_back({u, weight}); 
    }
    bool findNode(const std::vector<Node>& visited, const Node& value) {
        for (const auto& node : visited) {
            if (node == value) {
                return true;
            }
        }
        return false;
    }


    float pifagor(Node node, Node homeID) {
        return std::sqrt((node.x - homeID.x) * (node.x - homeID.x) + (node.y - homeID.y) * (node.y - homeID.y));
    }

    Node closestUzel(){
        float minDist = std::numeric_limits<float>::max();
        float dist;
        Node closestNode;
        for (const auto& entry : adj) {
            const Node& node = entry.first;
            dist = pifagor(node, homeID);
            if (dist < minDist){
                minDist = dist;
                closestNode = node;
            }
        }

        std::cout << std::fixed << std::setprecision(7) << "(" << closestNode.x << ", " << closestNode.y << ") ";

        return closestNode;
    }

    bool bfs(const Node& start, const Node& target, std::vector<Node>& path) {
        std::unordered_set<Node, NodeHash> visited; 
        std::unordered_map<Node, Node, NodeHash> parent; 

        std::queue<Node> q; 
        q.push(start);
        visited.insert(start);

        while (!q.empty()) {
            Node current = q.front();
            q.pop();

            if (current == target) {
                Node step = target;
                while ((step == start) == false) {
                    path.push_back(step);
                    step = parent[step];
                }
                path.push_back(start);
                for (size_t i = 0, j = path.size() - 1; i < j; ++i, --j) {
    std::swap(path[i], path[j]);
}
                return true;
            }
            for (const auto& neighbor : adj[current]) {
                if (visited.find(neighbor.first) == visited.end()) {
                    visited.insert(neighbor.first);
                    parent[neighbor.first] = current;
                    q.push(neighbor.first);
                }
            }
        }
        return false; 
    }

    void findShortestPathBFS(const Node& start, const Node& target) {
        std::vector<Node> path;
        if (bfs(start, target, path)) {
            std::cout << "BFS Кратчайший путь найден от homeID до itmoID: ";
             for (const auto& node : path) {
                 std::cout << "(" << node.x << ", " << node.y << ") ";
             }
             std::cout << std::endl;
        } else {
            std::cout << "Путь не найден от homeID до itmoID." << std::endl;
        }
    }

bool dfs(const Node& current, const Node& target, 
            std::unordered_set<Node, NodeHash>& visited, 
            std::vector<Node>& path, 
            std::vector<Node>& best_path) {
        if (visited.find(current) != visited.end()) {
            return false; // Узел уже посещен
        }
        visited.insert(current); 
        path.push_back(current); 

        if (current == target) {
            if (best_path.empty() || path.size() < best_path.size()) {
                best_path = path; // Обновляем кратчайший путь
            }
        } else {
            for (const auto& neighbor : adj[current]) {
                if (visited.find(neighbor.first) == visited.end()) {
                    dfs(neighbor.first, target, visited, path, best_path);
                }
            }
        }

        path.pop_back(); // Удаляем узел из текущего пути перед возвратом
        visited.erase(current); // Сбрасываем посещённость для других путей
        return !best_path.empty(); // Путь найден, если best_path не пуст
    }





    void findPathDFS(const Node& homeID, const Node& itmoID) {
        std::unordered_set<Node, NodeHash> visited;
        std::vector<Node> path;
        std::vector<Node> best_path;
        float min_cost = std::numeric_limits<float>::max(); 

        dfs(homeID, itmoID, visited, path, best_path);
        
        if (!best_path.empty()) {
            std::cout << "Путь (DFS от homeID до itmoID: ";
             for (const auto& node : best_path) {
                 std::cout << "(" << node.x << ", " << node.y << ") ";
             }
            std::cout << "\nКоличество рёбер: " << best_path.size() - 1 << std::endl;
        } else {
            std::cout << "Путь не найден от homeID до itmoID." << std::endl;
        }
    }




void dijkstra(const Node& start, const Node& target) {
    if (start == target) {
        std::cout << "Начальный и целевой узлы совпадают. Расстояние = 0" << std::endl;
        std::cout << "Путь: (" << start.x << ", " << start.y << ")" << std::endl;
        return;
    }

    std::unordered_map<Node, float, NodeHash> distances;
    for (const auto& entry : adj) {
        distances[entry.first] = std::numeric_limits<float>::max();
    }
    distances[start] = 0; 

    using PQElement = std::pair<float, Node>;
    std::priority_queue<PQElement, std::vector<PQElement>, std::greater<>> pq;
    pq.push({0, start});

    std::unordered_set<Node, NodeHash> visited;
    std::unordered_map<Node, Node, NodeHash> previous;

    while (!pq.empty()) {
        auto [currentDistance, currentNode] = pq.top();
        pq.pop();

        if (visited.find(currentNode) != visited.end()) continue;

        visited.insert(currentNode);
        if (currentNode == target) break;

        for (const auto& neighbor : adj[currentNode]) {
            const Node& neighborNode = neighbor.first;
            float weight = neighbor.second;

            if (visited.find(neighborNode) == visited.end()) {
                float newDistance = currentDistance + weight;
                if (newDistance < distances[neighborNode]) {
                    distances[neighborNode] = newDistance;
                    pq.push({newDistance, neighborNode});
                    previous[neighborNode] = currentNode;
                }
            }
        }
    }

    if (distances[target] < std::numeric_limits<float>::max()) {
        std::cout << "Кратчайший путь найден: расстояние = " << distances[target] << std::endl;
        std::vector<Node> path;
        for (Node at = target; at != start; at = previous[at]) {
            if (previous.find(at) == previous.end()) {
                std::cout << "Ошибка: Путь к узлу отсутствует." << std::endl;
                return;
            }
            path.push_back(at);
        }
        path.push_back(start);
        for (size_t i = 0, j = path.size() - 1; i < j; ++i, --j) {
    std::swap(path[i], path[j]);
}
        std::cout << "Путь: ";
        for (const auto& node : path) {
            std::cout << "(" << node.x << ", " << node.y << ") ";
        }
        std::cout << std::endl;
    } else {
        std::cout << "Целевой узел недостижим." << std::endl;
    }
}




    void measureDFS(Graph& graph, const Node& start, const Node& target) {
        std::unordered_set<Node, NodeHash> visited;
        std::vector<Node> path, best_path;

        auto startTime = std::chrono::high_resolution_clock::now();
        graph.dfs(start, target, visited, path, best_path);
        auto endTime = std::chrono::high_resolution_clock::now(); 

        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();
        std::cout << "Время выполнения DFS: " << duration << " мкс" << std::endl;
    }

    void measureBFS(Graph& graph, const Node& start, const Node& target) {
        std::vector<Node> path;

        auto startTime = std::chrono::high_resolution_clock::now(); 
        graph.bfs(start, target, path);
        auto endTime = std::chrono::high_resolution_clock::now(); 

        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();
        std::cout << "Время выполнения BFS: " << duration << " мкс" << std::endl;
    }

    void measureDijkstra(Graph& graph, const Node& start, const Node& target) {
        auto startTime = std::chrono::high_resolution_clock::now(); 
        graph.dijkstra(start, target);
        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();
        std::cout << "Время выполнения Дейкстры: " << duration << " мкс" << std::endl;
    }

    void printGraph() const {
         for (const auto& entry : adj) {
             const Node& node = entry.first;
             std::cout << "Node (" << node.x << ", " << node.y << ") -> ";
             for (const auto& neighbor : entry.second) {
                 std::cout << "(" << neighbor.first.x << ", " << neighbor.first.y 
                           << ", weight: " << neighbor.second << ") ";
             }
             std::cout << std::endl;
         }
     }
};

int main() {
    Graph graph;

    std::ifstream file("spb_graph.txt");
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл spb_graph.txt" << std::endl;
        return 1;
    }
    std::cout << "Файл spb_graph.txt успешно открыт." << std::endl;

    std::string line;
    while (getline(file, line)) {
        try {
            size_t pos = 0, next_pos;

            next_pos = line.find(",", pos);
            if (next_pos == std::string::npos) break;
            float x1 = std::stof(line.substr(pos, next_pos - pos));

            pos = next_pos + 1;
            next_pos = line.find(":", pos);
            if (next_pos == std::string::npos) break;
            float y1 = std::stof(line.substr(pos, next_pos - pos));

            Node node1(x1, y1); 
            

            pos = next_pos + 1;
            while (pos < line.size()) {
                next_pos = line.find(";", pos);
                std::string neighbor = line.substr(pos, next_pos - pos);

                size_t sub_pos = 0, sub_next_pos;

                sub_next_pos = neighbor.find(",", sub_pos);
                if (sub_next_pos == std::string::npos) break;
                float x2 = std::stof(neighbor.substr(sub_pos, sub_next_pos - sub_pos));

                sub_pos = sub_next_pos + 1;
                sub_next_pos = neighbor.find(",", sub_pos);
                if (sub_next_pos == std::string::npos) break;
                float y2 = std::stof(neighbor.substr(sub_pos, sub_next_pos - sub_pos));


                sub_pos = sub_next_pos + 1;
                if (sub_pos >= neighbor.size()) break;
                float weight = std::stof(neighbor.substr(sub_pos));

                Node node2(x2, y2);
                graph.addEdge(node1, node2, weight);

                if (next_pos == std::string::npos) break;
                pos = next_pos + 1;
            }
        } catch (const std::exception& e) {
            std::cerr << "Ошибка обработки строки: " << line << " (" << e.what() << ")" << std::endl;
        }
    }

    file.close();

    Node start = Node{30.3862324, 59.8666916}; // home
    Node target = Node{30.3080368, 59.9573021}; // itmo
    std::cout << "Замер времени выполнения алгоритмов:" << std::endl;
    //graph.printGraph();
    graph.measureDFS(graph, start , target);     
    //graph.measureBFS(graph, start, target);      
    //graph.measureDijkstra(graph, start, target);        
    //graph.findPathDFS(start, target);
    //graph.findShortestPathBFS();
    //graph.dijkstra(start, target); 
    return 0;
}
