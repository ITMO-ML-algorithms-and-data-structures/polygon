#include <iostream>
#include <math.h>
#include <unordered_map>
#include <vector>
#include <queue>
#include <utility>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
using namespace std;


struct Node {
    double lon, lat;
    int node_id;
    vector<pair<Node*, double>> neighbours;

    Node(double lon1, double lat1) {
        lon = lon1;
        lat = lat1;
        neighbours = vector<pair<Node*, double>>();
    }

    void addNeighbour(Node* neighbour, double distance) {
        neighbours.push_back(make_pair(neighbour, distance));
    }

    void printNeighbours() {
        cout << lat << lon << endl;
        for (auto neighbour : neighbours) {
            cout << neighbour.first->lon << " " << neighbour.first->lat << " " << neighbour.second << endl;
        }
        cout << endl;
    }

};

struct Graph {
    vector<Node*> nodes;

    void addNode(Node* new_node) {
        nodes.push_back(new_node);
    }

    void connectNodes(Node* node1, Node* node2, double distance) {
        node1->addNeighbour(node2, distance);
        node2->addNeighbour(node1, distance);
    }

    Node* find_closest_node(double lat, double lon) {
        // Функция для поиска в графе узла, который ближе всего находится,к указанной точке,
        // которую вы выбрали на карте
        double min_distance = 99999;
        Node* node_founded = nullptr;

        for (auto node : nodes) {
            double distance = sqrt(pow (node->lat - lat, 2) + pow(node->lon - lon, 2));
            if (distance < min_distance) {
                node_founded = node;
                min_distance = distance;
            }
        }

        return node_founded;
    }

    vector<Node*> bfs(Node* start, Node* end) {
        queue<Node*> q;
        q.push(start);

        vector<int> visited(nodes.size(), -1);
        visited[start->node_id] = start->node_id;

        while (q.empty() == false) {
            Node* current = q.front();
            q.pop();

            if (current == end) {
                vector<Node*> result;
                Node* node = end;

                while (visited[node->node_id] != start->node_id) {
                    result.push_back(node);
                    node = nodes[visited[node->node_id]];
                }

                result.push_back(node);
                result.push_back(start);
                reverse(result.begin(), result.end());
                return result;
            }

            for (pair neighbour_node : current->neighbours) {
                Node* neighbour = neighbour_node.first;
                if (visited[neighbour->node_id] < 0) {
                    q.push(neighbour);
                    visited[neighbour->node_id] = current->node_id;
                }
            }
        }
    }


    vector<Node*> dfs(Node* start, Node* end) {
        stack<pair<Node*, int>> stack;
        vector<int> visited(nodes.size(), -1);

        stack.push(make_pair(start, start->node_id));
        while (!stack.empty()) {
            pair<Node*, int> current = stack.top();
            stack.pop();

            if (visited[current.first->node_id] < 0) {
                visited[current.first->node_id] = current.second;

                if (current.first == end) {
                    vector<Node*> way;
                    Node* node = current.first;
                    while (node != start) {
                        way.push_back(node);
                        node = nodes[visited[node->node_id]];
                    }
                    way.push_back(node);
                    reverse(way.begin(), way.end());
                    return way;
                }

                for (pair neighbour_node : current.first->neighbours) {
                    stack.push(make_pair(neighbour_node.first, current.first->node_id));
                }
            }
        }
    }


    vector<Node*> dijkstra(Node* start, Node* end) {
        unordered_map<int, double> distances;
        for (Node* node : nodes) distances[node->node_id] = node->node_id == start->node_id ? 0 : -1;

        unordered_map<Node*, Node*> previous;
        priority_queue<pair<double, Node*>, vector<pair<double, Node*>>, greater<pair<double, Node*>>>  pq;
        pq.push(pair(0, start));

        while (!pq.empty()) {
            pair<double, Node*> current_pair = pq.top();
            pq.pop();
            Node* current = current_pair.second;

            if (current == end) {
                vector<Node*> way;
                way.push_back(end);
                Node* node = current;
                while (previous[node] != start) {
                    node = previous[node];
                    way.push_back(node);
                }
                way.push_back(start);
                reverse(way.begin(), way.end());
                return way;
            }

            for (pair<Node*, double> neighbour : current->neighbours) {
                double newDistance = distances[current->node_id] + neighbour.second;
                double neighbourDistance = distances[neighbour.first->node_id];

                if (neighbourDistance == -1.0 || newDistance < neighbourDistance) {
                    previous[neighbour.first] = current;
                    pq.push(pair(newDistance, neighbour.first));
                    distances[neighbour.first->node_id] = newDistance;
                }

            }
        }

        return {};
    }

    vector<Node*> A_star(Node* start, Node* end) {
        unordered_map<int, double> distances;
        for (Node* node : nodes) distances[node->node_id] = node->node_id == start->node_id ? 0 : -1;

        unordered_map<Node*, Node*> previous;
        priority_queue<pair<double, Node*>, vector<pair<double, Node*>>, greater<pair<double, Node*>>>  pq;
        pq.push(pair(0, start));

        while (!pq.empty()) {
            pair<double, Node*> current = pq.top();
            pq.pop();

            if (current.second == end) {
                vector<Node*> way;
                way.push_back(end);
                Node* node = current.second;
                while (previous[node] != start) {
                    node = previous[node];
                    way.push_back(node);
                }
                way.push_back(start);
                reverse(way.begin(), way.end());
                return way;
            }

            for (pair<Node*, double> neighbour : current.second->neighbours) {
                double newDistance = distances[current.second->node_id] + neighbour.second;
                double neighbourDistance = distances[neighbour.first->node_id];

                if (neighbourDistance == -1.0 || newDistance < neighbourDistance) {
                    previous[neighbour.first] = current.second;
                    pq.push(pair(newDistance + sqrt(pow (neighbour.first->lat - end->lat, 2) + pow(neighbour.first->lon - end->lon, 2)), neighbour.first));
                    distances[neighbour.first->node_id] = newDistance;
                }

            }
        }

        return {};
    }

    void print_nodes() {
        for (auto node : nodes) {
            cout << node->lat << "," << node->lon << "  ";
        }
        cout << endl;
    }

};



void readFile(const string& filename, Graph& graph) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Не удалось открыть файл: " << filename << endl;
        return;
    }

    unordered_map<string, Node*> nodeMap;

    string line;
    while (getline(file, line)) {
        istringstream ss(line);

        string coords;
        getline(ss, coords, ':');
        size_t pos = coords.find(',');

        double lon = stod(coords.substr(0, pos));
        double lat = stod(coords.substr(pos + 1));

        string key = to_string(lon) + "," + to_string(lat);

        Node* currentNode;
        if (nodeMap.count(key) > 0) {
            currentNode = nodeMap[key];
        } else {
            currentNode = new Node(lon, lat);
            nodeMap[key] = currentNode;
            graph.addNode(currentNode);
        }

        string neighbor;
        while (getline(ss, neighbor, ';')) {
            if (neighbor.empty()) continue;

            istringstream neighborStream(neighbor);

            string coord1;
            string coord2;
            getline(neighborStream, coord1, ',');
            getline(neighborStream, coord2, ',');

            double neighborLon = stod(coord1);
            double neighborLat = stod(coord2);

            string distStr;
            getline(neighborStream, distStr);

            double distance = stod(distStr);

            string neighborKey = to_string(neighborLon) + "," + to_string(neighborLat);

            Node* neighborNode;
            if (nodeMap.count(neighborKey) > 0) {
                neighborNode = nodeMap[neighborKey];
            } else {
                neighborNode = new Node(neighborLon, neighborLat);
                nodeMap[neighborKey] = neighborNode;
                graph.addNode(neighborNode);
            }

            graph.connectNodes(currentNode, neighborNode, distance);
        }
    }

    file.close();
}

void printGraph(Graph& graph) {
    // Вывод информации о графе
    cout << "Граф содержит " << graph.nodes.size() << " узлов." << endl;
    for (Node* node : graph.nodes) {
        cout << "Узел (" << node->lon << ", " << node->lat << "):" << endl;
        for (const auto& neighbour : node->neighbours) {
            cout << "\tСосед (" << neighbour.first->lon << ", " << neighbour.first->lat << ") расстояние: " << neighbour.second << endl;
        }
    }
}

void printWay(vector<Node*>& way,int step = 10) {
    for (int i = 0; i < way.size(); i += step) {
        cout << way[i]->lat << "," << way[i]->lon << endl;
    }
    cout << endl;
}

void time(string func, Graph& graph, Node* start, Node* end) {
    auto start_time = chrono::high_resolution_clock::now();
    vector<Node*> way;
    double distance = 0;

    if (func == "bfs") {
        way = graph.bfs(start, end);
    }
    else if (func == "dfs") {
        way = graph.dfs(start, end);
    }
    else if (func == "dijkstra") {
        way = graph.dijkstra(start, end);
    }
    else if (func == "A_star") {
        way = graph.A_star(start, end);
    }

    auto end_time = chrono::high_resolution_clock::now();
    chrono::duration<double, std::milli> elapsed = end_time - start_time;

    for (int i = 0; i < way.size() - 1; i++) {
        for (pair<Node*, double> node : way[i]->neighbours) {
            if (node.first == way[i + 1]) {
                distance += node.second;
            }
        }
    }

    cout << "Время выполнения " << func << ": " << elapsed.count() << " мс" << ", " << "Количесво вершин: " << to_string(way.size()) << ", Длина пути: " << to_string(distance) << endl;
    // printWay(way, 1);
}

int main() {
    string filename = "/Users/stupichev/CLionProjects/Алгосы/polygon/spb_graph.txt";

    Graph graph;
    readFile(filename, graph);

    for (int i = 0; i < graph.nodes.size(); i++) {
        graph.nodes[i]->node_id = i;
    }

    Node* start = graph.nodes[graph.find_closest_node(59.938712, 30.251172)->node_id];
    Node* end = graph.nodes[graph.find_closest_node(59.956655, 30.310857)->node_id];

    time("bfs", graph, start, end);
    time("dfs", graph, start, end);
    time("dijkstra", graph, start, end);
    time("A_star", graph, start, end);

    return 0;
}