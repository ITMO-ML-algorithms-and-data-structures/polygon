#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <sstream>
#include <chrono>
#include <map>
#include <cmath>
#include <queue>
#include <stack>


struct Node {

    double lon, lat;
    std::vector<std::pair<Node*, double>> adj_nodes;

    Node(double _lon, double _lat) : lon(_lon), lat(_lat), adj_nodes({}) {};

};


class Graph {

public:
    std::map<std::pair<double, double>, Node*> nodes;
    Graph() : nodes({}) {};

    void addEdge(Node* from, Node* to, double weight = 1);
    void parseFromFile(const std::string& fname);

    Node* findClosestNode(double lon, double lat);

    std::vector<Node*> BFS(Node* start, Node* target);
    std::vector<Node*> DFS(Node* start, Node* target);
    std::vector<Node*> Dijkstra(Node* start, Node* target);
    std::vector<Node*> AStar(Node* start, Node* target);

};


void Graph::addEdge(Node* from, Node* to, double weight) {

    for (auto i : from->adj_nodes)
        if (i.first == to)
            return;

    from->adj_nodes.push_back(std::make_pair(to, weight));
    to->adj_nodes.push_back(std::make_pair(from, weight));

}

void Graph::parseFromFile(const std::string& fname) {

    std::ifstream file(fname);

    while (!file.eof()) {

        std::string fstring;
        std::getline(file, fstring);

        if (fstring.size() == 0) continue;
        fstring.erase(fstring.end() - 1);

        std::stringstream ss(fstring);

        std::string node_lon_s, node_lat_s;
        std::getline(ss, node_lon_s, ',');
        std::getline(ss, node_lat_s, ':');

        double node_lon, node_lat;
        node_lon = std::stod(node_lon_s);
        node_lat = std::stod(node_lat_s);

        if (this->nodes[std::make_pair(node_lon, node_lat)] == nullptr)
            this->nodes[std::make_pair(node_lon, node_lat)] = new Node(node_lon, node_lat);

        Node* node = this->nodes[std::make_pair(node_lon, node_lat)];

        while (!ss.eof()) {

            std::string adj_node_lon_s, adj_node_lat_s, adj_node_weight_s;
            std::getline(ss, adj_node_lon_s, ',');
            std::getline(ss, adj_node_lat_s, ',');
            std::getline(ss, adj_node_weight_s, ';');

            double adj_node_lon, adj_node_lat, adj_node_weight;
            adj_node_lon = std::stod(adj_node_lon_s);
            adj_node_lat = std::stod(adj_node_lat_s);
            adj_node_weight = std::stod(adj_node_weight_s);

            if (this->nodes[std::make_pair(adj_node_lon, adj_node_lat)] == nullptr)
                this->nodes[std::make_pair(adj_node_lon, adj_node_lat)] = new Node(adj_node_lon, adj_node_lat);

            Node* adj_node = this->nodes[std::make_pair(adj_node_lon, adj_node_lat)];

            this->addEdge(node, adj_node, adj_node_weight);

        }

    }

}

Node* Graph::findClosestNode(double lon, double lat) {

    Node* closestNode = nullptr;
    double minDist = std::numeric_limits<double>::max();

    for (auto i : this->nodes) {

        double dist = std::sqrt(std::pow(i.second->lon - lon, 2) + std::pow(i.second->lat - lat, 2));

        if (dist < minDist) {
            minDist = dist;
            closestNode = i.second;
        }

    }

    return closestNode;

}

std::vector<Node*> Graph::BFS(Node* start, Node* target) {

    std::queue<Node*> queue;
    std::map<Node*, bool> visited;
    std::map<Node*, Node*> parent;

    queue.push(start);

    std::vector<Node*> min_path = {};

    while (!queue.empty()) {

        Node* cur = queue.front();
        queue.pop();

        if (cur == target) {
            std::cout << "Found path\n";
            for (Node* i = cur; i != nullptr; i = parent[i])
                min_path.push_back(i);

            std::reverse(min_path.begin(), min_path.end());
            return min_path;
        }

        if (visited[cur]) continue;

        visited[cur] = true;


        for (auto i : cur->adj_nodes) {
            if (parent[i.first] == nullptr && i.first != start)
                parent[i.first] = cur;
            if (!visited[i.first])
                queue.push(i.first);
        }

    }

    std::cout << "There is no path\n";

    return min_path;

}

std::vector<Node*> Graph::DFS(Node* start, Node* target) {

    std::stack<std::pair<Node*, int>> stack;
    std::map<Node*, bool> visited;
    std::map<Node*, Node*> parent;
    std::vector<Node*> min_path;

    stack.push(std::make_pair(start, 0));

    while (!stack.empty()) {

        auto& [cur, depth] = stack.top();
        stack.pop();

        visited[cur] = true;

        if (cur == target && (depth < min_path.size() || min_path.size() == 0)) {
            std::cout << "Found path\n";
            min_path.clear();
            for (Node* i = cur; i != nullptr; i = parent[i])
                min_path.push_back(i);
        }

        for (auto i : cur->adj_nodes) {

            if (parent[i.first] == nullptr && !visited[i.first])
                parent[i.first] = cur;
            
            if (!visited[i.first])
                stack.push(std::make_pair(i.first, depth + 1));

        }


    }

    std::reverse(min_path.begin(), min_path.end());
    return min_path;

}

std::vector<Node*> Graph::Dijkstra(Node* start, Node* target) {

    using dist_pair = std::pair<double, Node*>;

    std::map<Node*, double> dist;
    for (auto i : this->nodes)
        dist[i.second] = std::numeric_limits<double>::max();
    dist[start] = 0;

    std::map<Node*, bool> visited;
    std::priority_queue<dist_pair, std::vector<dist_pair>, std::greater<dist_pair>> priority_queue;
    std::map<Node*, Node*> parent;

    Node* cur = start;

    while (visited.size() != this->nodes.size()) {

        for (auto& [adj_node, weight] : cur->adj_nodes) {
            if (!visited[adj_node]) {
                if (dist[cur] + weight < dist[adj_node]) {
                    dist[adj_node] = dist[cur] + weight;
                    parent[adj_node] = cur;
                }
                priority_queue.push(std::make_pair(dist[adj_node], adj_node));
            }
        }

        if (priority_queue.size() == 0)
            break;

        visited[cur] = true;

        while (visited[cur]) {
            cur = priority_queue.top().second;
            priority_queue.pop();
        }

    }

    std::vector<Node*> path;

    for (Node* i = target; i != nullptr; i = parent[i])
        path.push_back(i);

    std::reverse(path.begin(), path.end());

    if (path[0] != start || path[path.size() - 1] != target)
        return {};

    return path;

}

std::vector<Node*> Graph::AStar(Node* start, Node* target) {

    using dist_pair = std::pair<std::pair<double, double>, Node*>;

    std::map<Node*, double> approximate_cost;
    std::map<Node*, double> cost;
    std::map<Node*, Node*> parent;
    std::map<Node*, bool> visited;

    std::priority_queue<dist_pair, std::vector<dist_pair>, std::greater<dist_pair>> priority_queue;

    for (auto& [_, node] : this->nodes) {
        approximate_cost[node] = std::sqrt(std::pow(node->lon - target->lon, 2) + std::pow(node->lat - target->lat, 2));
        cost[node] = std::numeric_limits<double>::max();
    }

    cost[start] = 0;
    priority_queue.push(std::make_pair(std::make_pair(approximate_cost[start] + cost[start], approximate_cost[start]), start));

    Node* cur = start;

    while (visited.size() != this->nodes.size()) {

        for (auto& [adj_node, weight] : cur->adj_nodes) {
            if (!visited[adj_node]) {
                if (cost[cur] + weight < cost[adj_node]) {
                    cost[adj_node] = cost[cur] + weight;
                    parent[adj_node] = cur;
                }
                priority_queue.push(std::make_pair(std::make_pair(approximate_cost[adj_node] + cost[adj_node], approximate_cost[adj_node]), adj_node));
            }
        }

        if (priority_queue.size() == 0) break;

        visited[cur] = true;

        while (visited[cur] && priority_queue.size() > 0) {
            cur = priority_queue.top().second;
            priority_queue.pop();
        }

    }

    std::vector<Node*> path;

    for (Node* i = target; i != nullptr; i = parent[i])
        path.push_back(i);

    std::reverse(path.begin(), path.end());

    return path;

}
