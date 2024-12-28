#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <unordered_set>
#include <queue>
#include <stack>
#include <chrono>
using namespace std;

//структуры для хранения графа
// помощь для нуждающихся увидел позже (
struct Node {
    double lon, lat;
    bool operator==(const Node& other) const {
        return lon == other.lon && lat == other.lat;
    }
};

struct NodeHash {
    size_t operator()(const Node& node) const {
        return hash<double>()(node.lon) ^ hash<double>()(node.lat);
    }
};

struct Edge {
    Node to;
    double weight;
};

struct Compare {
    bool operator()(const std::pair<double, Node>& a, const std::pair<double, Node>& b) {
        return a.first > b.first;
    }
};

unordered_map<Node, vector<Edge>, NodeHash> parseGraphLine(const string& line) {
    unordered_map<Node, vector<Edge>, NodeHash> graph;
    stringstream ss(line);
    string segment;
    if (getline(ss, segment, ':')) {
        stringstream nodeStream(segment);
        string lonStr, latStr;
        if (getline(nodeStream, lonStr, ',') && getline(nodeStream, latStr, ',')) {
            Node from = {stod(lonStr), stod(latStr)};
            string edgesPart;
            if (getline(ss, edgesPart)) {
                stringstream edgesStream(edgesPart);
                string edgeData;
                while (getline(edgesStream, edgeData, ';')) {
                    stringstream edgeStream(edgeData);
                    string lon2Str, lat2Str, weightStr;
                    if (getline(edgeStream, lon2Str, ',') &&
                        getline(edgeStream, lat2Str, ',') &&
                        getline(edgeStream, weightStr)) {
                        Node to = {stod(lon2Str), stod(lat2Str)};
                        double weight = stod(weightStr);
                        graph[from].push_back({to, weight});
                        graph[to].push_back({from, weight});
                    }
                }
            }
        }
    }
    return graph;
}


unordered_map<Node, vector<Edge>, NodeHash> parseGraphFromFile(const string& filename) {
    unordered_map<Node, vector<Edge>, NodeHash> fullGraph;
    ifstream file(filename);
    string line;
    if (!file.is_open()) {
        cout << "нельзя прочитать " << filename << endl;
        return fullGraph;
    }
    while (getline(file, line)) {
        if (!line.empty()) {
            auto partialGraph = parseGraphLine(line);
            for (const auto& [from, edges] : partialGraph) {
                fullGraph[from].insert(fullGraph[from].end(), edges.begin(), edges.end());
            }
        }
    }
    file.close();
    return fullGraph;
}

pair<Node, Node> findNear(double& lon, double& lat, double& lon1, double& lat1, unordered_map<Node, vector<Edge>, NodeHash>& graph) {
    double min_error = INFINITY;
    double min_error1 = INFINITY;
    Node start{};
    Node end{};
    for (const auto& [from, edges] : graph) {
        if (sqrt(pow(from.lon - lon, 2) + pow(from.lat - lat, 2)) < min_error) {
            start = from;
            min_error = sqrt(pow(from.lon - lon, 2) + pow(from.lat - lat, 2));
        }
        if (sqrt(pow(from.lon - lon1, 2) + pow(from.lat - lat1, 2)) < min_error1) {
            end = from;
            min_error1 = sqrt(pow(from.lon - lon1, 2) + pow(from.lat - lat1, 2));
        }
    }
    return make_pair(start, end);
}

vector<Node> BFS(Node& start, Node& end, unordered_map<Node, vector<Edge>, NodeHash>& graph) {
    unordered_map<Node, int, NodeHash> distances;
    unordered_map<Node, Node, NodeHash> parents;
    unordered_set<Node, NodeHash> visited;
    queue<Node> q;
    q.push(start);
    distances[start] = 0;
    while (!q.empty()) {
        Node current = q.front();
        q.pop();
        if (current == end) {
            vector<Node> path;
            for (Node at = end; at != start; at = parents[at]) {
                path.push_back(at);
            }
            path.push_back(start);
            reverse(path.begin(), path.end());
            return path;
        }
        if (visited.find(current) != visited.end()) {
            continue;
        }
        visited.insert(current);
        for (const Edge& edge : graph[current]) {
            if (visited.find(edge.to) == visited.end()) {
                q.push(edge.to);
                parents[edge.to] = current;
            }
        }
    }
    return {};
}

vector<Node> DFS(Node& start, Node& end, unordered_map<Node, vector<Edge>, NodeHash>& graph) {
    unordered_map<Node, Node, NodeHash> parents;
    unordered_set<Node, NodeHash> visited;
    stack<Node> q;
    q.push(start);
    while (!q.empty()) {
        Node current = q.top();
        q.pop();
        if (current == end) {
            vector<Node> path;
            for (Node at = end; at != start; at = parents[at]) {
                path.push_back(at);
            }
            path.push_back(start);
            reverse(path.begin(), path.end());
            return path;
        }
        if (visited.find(current) != visited.end()) {
            continue;
        }
        visited.insert(current);
        for (const Edge& edge : graph[current]) {
            if (visited.find(edge.to) == visited.end()) {
                q.push(edge.to);
                parents[edge.to] = current;
            }
        }
    }
    return {};
}

pair<vector<Node>, double> Dijkstra(Node& start, Node& end, unordered_map<Node, vector<Edge>, NodeHash>& graph) {
    priority_queue<pair<double, Node>, vector<pair<double, Node>>, Compare> pq;
    unordered_map<Node, double, NodeHash> dist;
    unordered_map<Node, Node, NodeHash> parents;
    unordered_set<Node, NodeHash> visited;
    for (const auto& [node, edges] : graph) {
        dist[node] = INFINITY;
    }
    dist[start] = 0.0;
    pq.emplace(0.0, start);
    while (!pq.empty()) {
        Node current = pq.top().second;
        double currentDist = pq.top().first;
        pq.pop();
        if (visited.find(current) != visited.end()) {
            continue;
        }
        visited.insert(current);
        if (current == end) {
            vector<Node> path;
            double totalDist = dist[end];
            for (Node at = end; at != start; at = parents[at]) {
                path.push_back(at);
            }
            path.push_back(start);
            reverse(path.begin(), path.end());
            return {path, totalDist};
        }
        for (const Edge& edge : graph[current]) {
            if (visited.find(edge.to) == visited.end()) {
                double newDist = currentDist + edge.weight;
                if (newDist < dist[edge.to]) {
                    dist[edge.to] = newDist;
                    parents[edge.to] = current;
                    pq.emplace(newDist, edge.to);
                }
            }
        }
    }
    return {{}, -1};
}

pair<vector<Node>, double> A_star(Node& start, Node& end, unordered_map<Node, vector<Edge>, NodeHash>& graph) {
    priority_queue<pair<double, Node>, vector<pair<double, Node>>, Compare> pq;
    unordered_map<Node, double, NodeHash> g_score;
    unordered_map<Node, double, NodeHash> f_score;
    unordered_map<Node, Node, NodeHash> parents;
    unordered_set<Node, NodeHash> visited;
    auto heuristic = [](const Node& a, const Node& b) -> double {
        return a.lon - b.lon + a.lat - b.lat;
    };
    for (const auto& [node, edges] : graph) {
        g_score[node] = INFINITY;
        f_score[node] = INFINITY;
    }
    g_score[start] = 0.0;
    f_score[start] = heuristic(start, end);
    pq.emplace(f_score[start], start);
    while (!pq.empty()) {
        Node current = pq.top().second;
        pq.pop();
        if (current == end) {
            vector<Node> path;
            double totalDist = g_score[end];
            for (Node at = end; at != start; at = parents[at]) {
                path.push_back(at);
            }
            path.push_back(start);
            reverse(path.begin(), path.end());
            return {path, totalDist};
        }
        if (visited.find(current) != visited.end()) {
            continue;
        }
        visited.insert(current);
        for (const Edge& edge : graph[current]) {
            if (visited.find(edge.to) != visited.end()) {
                continue;
            }
            double new_g_score = g_score[current] + edge.weight;
            if (new_g_score < g_score[edge.to]) {
                g_score[edge.to] = new_g_score;
                f_score[edge.to] = new_g_score + heuristic(edge.to, end);
                parents[edge.to] = current;
                pq.emplace(f_score[edge.to], edge.to);
            }
        }
    }
    return {{}, -1};
}
// для того чтобы считать длину пути bfs и dfs
double calculate_distance(vector<Node>& path, unordered_map<Node, vector<Edge>, NodeHash>& graph) {
    double totalDist = 0;
    for (size_t i = 0; i < path.size() - 1; ++i) {
        const Node& current = path[i];
        const Node& next = path[i + 1];
        for (const Edge& edge : graph[current]) {
            if (edge.to == next) {
                totalDist += edge.weight;
                break;
            }
        }
    }
    return totalDist;
}
int main() {
    string filename = "/Users/user/CLionProjects/polygon-1/spb_graph.txt";
    unordered_map<Node, vector<Edge>, NodeHash> graph = parseGraphFromFile(filename);
    cout << fixed << setprecision(7);
    double lon1, lat1, lon2, lat2;
    lon1 = 30.432224;
    lat1 = 59.945293;
    lon2 = 30.308108;
    lat2 = 59.957238;
    pair<Node, Node> node_pair = findNear(lon1, lat1, lon2, lat2, graph);
    Node start_node = node_pair.first;
    Node end_node = node_pair.second;

    auto start = chrono::high_resolution_clock::now();
    vector<Node> path_bfs = BFS(start_node, end_node, graph);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;
    cout << "BFS" << endl;
    cout <<"Длина пути: "<< calculate_distance(path_bfs, graph) << endl;
    cout << "Кол-во ребер: " << path_bfs.size() << endl;
    cout << "Время выполнения: " << elapsed.count() << " секунд" << endl;

    auto start1 = chrono::high_resolution_clock::now();
    vector<Node> path_dfs = DFS(start_node, end_node, graph);
    auto end1 = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed1 = end1 - start1;
    cout << "DFS" << endl;
    cout <<"Длина пути: "<< calculate_distance(path_dfs, graph) << endl;
    cout << "Кол-во ребер: " << path_dfs.size() << endl;
    cout << "Время выполнения: " << elapsed1.count() << " секунд" << endl;

    auto start2 = chrono::high_resolution_clock::now();
    pair<vector<Node>, double> dist_path_dij = Dijkstra(start_node, end_node, graph);
    auto end2 = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed2 = end2 - start2;
    double rast = dist_path_dij.second;
    vector<Node> path_dij = dist_path_dij.first;
    cout << "DIJKSTRA" << endl;
    cout <<"Длина пути: "<< rast << endl;
    cout << "Кол-во ребер: " << path_dij.size() << endl;
    cout << "Время выполнения: " << elapsed2.count() << " секунд" << endl;

    auto start3 = chrono::high_resolution_clock::now();
    pair<vector<Node>, double> dist_path_astar = Dijkstra(start_node, end_node, graph);
    auto end3 = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed3 = end3 - start3;
    double rast_astar = dist_path_dij.second;
    vector<Node> path_astar = dist_path_dij.first;
    cout << "A*" << endl;
    cout <<"Длина пути: "<< rast_astar << endl;
    cout << "Кол-во ребер: " << path_astar.size() << endl;
    cout << "Время выполнения: " << elapsed3.count() << " секунд" << endl;
    return 0;
}
