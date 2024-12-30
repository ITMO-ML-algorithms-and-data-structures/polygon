#include <iostream>
#include <fstream>
#include <map>
#include <algorithm>
#include <ctime>
#include <vector>
#include <string>
#include <queue>
#include <cmath>
#include <iomanip>

using namespace std;

vector<string> split(const string& s, const string& delimiter = " ")
{
    vector<string> result;
    size_t start = 0;
    while (true)
    {
        size_t pos = s.find(delimiter, start);
        if (pos == string::npos)
        {
            result.push_back(s.substr(start));
            break;
        }
        result.push_back(s.substr(start, pos - start));
        start = pos + delimiter.size();
    }
    return result;
}

double distance(const pair<double, double>& point1, const pair<double, double>& point2) {
    double dx = point1.first - point2.first;
    double dy = point1.second - point2.second;
    return sqrt(dx*dx + dy*dy);
}

struct Node {
    double lon, lat;
    vector<pair<Node*, double>> nodes;
};


struct Graph {
    vector<Node*> nodes;
    map<pair<double, double>, Node*> pair2node;

    Node* find_closest_node(const double& lat, const double& lon) {
        double min_dist = numeric_limits<double>::infinity();
        Node* node_founded = nullptr;

        for (auto &node : nodes) {
            double dist = distance({node->lat, node->lon}, {lat, lon});
            if (dist < min_dist) {
                node_founded = node;
                min_dist = dist;
            }
        }

        return node_founded;
    }

    Node* add_node(const double& lat, const double& lon) {
        Node* node = new Node();
        node->lat = lat;
        node->lon = lon;
        nodes.push_back(node);
        return node;
    }

    void read_graph(const string& filename) {
        ifstream fin(filename);
        string line;
        while (getline(fin, line)) {

            if (!line.empty() && line.back() == ';') {
                line.pop_back();
            }
            replace(line.begin(), line.end(), ':', ';');
            replace(line.begin(), line.end(), ';', ' ');

            vector<string> tokens = split(line);
            vector<string> tmp = split(tokens[0], ",");

            pair<double, double> from = {stod(tmp[1]), stod(tmp[0])};
            Node* parents_node;

            if (pair2node.count(from)) {
                parents_node = pair2node[from];
            } else {
                parents_node = add_node(stod(tmp[1]), stod(tmp[0]));
                pair2node[from] = parents_node;
            }

            for (int i = 1; i < tokens.size(); i++) {
                vector<string> tmp = split(tokens[i], ",");
                pair<double, double> to = {stod(tmp[1]), stod(tmp[0])};
                Node* child_node;
                if (pair2node.count(to)) {
                    child_node = pair2node[to];
                } else {
                    child_node = add_node(stod(tmp[1]), stod(tmp[0]));
                    pair2node[to] = child_node;
                }
                parents_node->nodes.emplace_back(child_node, stod(tmp[2]));
                child_node->nodes.emplace_back(parents_node, stod(tmp[2]));
            }

        }
    }

    vector<pair<Node*, double>> find_path_and_len(map<Node*, Node*>& parents, map<Node*, double>& edges_cost, Node* start, Node* end) {
        vector<Node*> path;
        Node* current = end;
        while (current != start) {
            path.push_back(current);
            current = parents[current];
        }
        path.push_back(start);
        reverse(path.begin(), path.end());
        vector<pair<Node*, double>> result;
        for (int i = 0; i < path.size(); i++) {
            result.push_back({path[i], edges_cost[path[i]]});
        }
        return result;
    }

    vector<Node*> find_path(map<Node*, Node*>& parents, Node* start, Node* end) {
        vector<Node*> path;
        Node* current = end;

        while (current != start) {
            path.push_back(current);
            current = parents[current];
        }

        path.push_back(start);
        reverse(path.begin(), path.end());
        return path;
    }

    void DFS_Recursive(map<Node*, bool>& visited, Node* start, map<Node*, Node*>& parents) {
        visited[start] = true;
        for (pair<Node*, double> neighbor : start->nodes) {
            if (!visited[neighbor.first]) {
                parents[neighbor.first] = start;
                DFS_Recursive(visited, neighbor.first, parents);
            }
        }
    }
 
    vector<Node*> DFS(Node* start, Node* end) {
        map<Node*, bool> visited;
        map<Node*, Node*> parents;
        parents[start] = nullptr;

        for (Node* node : nodes) {
            visited[node] = false;
        }

        DFS_Recursive(visited, start, parents);
        return find_path(parents, start, end);
    }

    vector<Node*> BFS(Node* start, Node* end) {
        map<Node*, bool> visited;
        map<Node*, Node*> parents;
        parents[start] = nullptr;

        for (Node* node : nodes) {
            visited[node] = false;
        }

        queue<Node*> cur_queue;
        cur_queue.push(start);
        visited[start] = true;

        while (!cur_queue.empty()) {
            Node* current = cur_queue.front();
            cur_queue.pop();

            if (current == end) {
                break;
            }
            
            for (pair<Node*, double> node : current->nodes) {
                if (!visited[node.first]) {
                    parents[node.first] = current;
                    visited[node.first] = true;
                    cur_queue.push(node.first);
                }
            }
        }
        return find_path(parents, start, end);
    }


    vector<pair<Node*, double>> Dijkstra(Node* start, Node* end) {
        map<Node*, double> dist;
        map<Node*, Node*> parents;
        map<Node*, double> edges_cost;
        parents[start] = nullptr;
        edges_cost[start] = 0;

        for (Node* node : nodes) {
            dist[node] = numeric_limits<double>::infinity();
        }

        dist[start] = 0;
        priority_queue<pair<double, Node*>, vector<pair<double, Node*>>, greater<>> cur_queue;
        cur_queue.emplace(0, start);

        while (!cur_queue.empty()) {
            pair<double, Node*> current = cur_queue.top();
            cur_queue.pop();

            if (dist[current.second] < current.first) {
                continue;
            }

            for (pair<Node*, double> node : current.second->nodes) {
                double new_dist = dist[current.second] + node.second;
                if (new_dist < dist[node.first]) {
                    parents[node.first] = current.second;
                    edges_cost[node.first] = node.second;
                    dist[node.first] = new_dist;
                    cur_queue.emplace(new_dist, node.first);
                }
            }
        }

        return find_path_and_len(parents, edges_cost, start, end);
    }
    
    vector<pair<Node*, double>> Astar(Node* start, Node* end) {
        map<Node*, double> dist;
        map<Node*, double> f;
        map<Node*, Node*> parents;
        map<Node*, double> edges_cost;
        map<Node*, bool> closed;
        parents[start] = nullptr;
        edges_cost[start] = 0;

        for (Node* node : nodes) {
            dist[node] = numeric_limits<double>::infinity();
            f[node] = numeric_limits<double>::infinity();
            closed[node] = false;
        }

        dist[start] = 0;
        f[start] = distance({start->lat, start->lon}, {end->lat, end->lon});
        priority_queue<pair<double, Node*>, vector<pair<double, Node*>>, greater<>> cur_queue;
        cur_queue.emplace(f[start], start);

        while (!cur_queue.empty()) {
            pair<double, Node*> current = cur_queue.top();
            cur_queue.pop();

            if (current.second == end) {
                return find_path_and_len(parents, edges_cost, start, end);
            }

            if (closed[current.second]) {
                continue;
            }

            closed[current.second] = true;
            for (pair<Node*, double> node : current.second->nodes) {
                if (closed[node.first]) {
                    continue;
                }

                double new_dist = dist[current.second] + node.second;
                if (new_dist < dist[node.first]) {
                    parents[node.first] = current.second;
                    edges_cost[node.first] = node.second;
                    dist[node.first] = new_dist;
                    f[node.first] = distance({node.first->lat, node.first->lon}, {end->lat, end->lon}) + new_dist;
                    cur_queue.emplace(f[node.first], node.first);
                }
            }
        }
        return find_path_and_len(parents, edges_cost, start, end);
    }
};



int main() {
    cout << setprecision(3);

    Graph graph;
    graph.read_graph("spb_graph.txt");
    cout << "Количество вершин: " << graph.nodes.size() << "\n";

    cout << "\n";

    Node* start = graph.find_closest_node(59.884690, 30.367749);
    Node* end = graph.find_closest_node(59.944134, 30.295449);

    cout << "Начало: " << start->lat << " " << start->lon << "\n";
    cout << "Конец: " << end->lat << " " << end->lon << "\n";

    cout << "\n";

    cout << "DFS\n";
    time_t time1 = clock();
    vector<Node*> path = graph.DFS(start, end);
    time_t time2 = clock();
    cout << "DFS длина пути: " << path.size() << "\n";
    cout << "DFS время: " << (double)(time2 - time1) / (double)(CLOCKS_PER_SEC) << "\n";

    cout << "\n";

    cout << "BFS\n";
    time_t time3 = clock();
    path = graph.BFS(start, end);
    time_t time4 = clock();
    cout << "BFS длина пути: " << path.size() << "\n";
    cout << "BFS время: " << (double)(time4 - time3) / (double)(CLOCKS_PER_SEC) << "\n";
    
    cout << "\n";

    time_t time5 = clock();
    vector<pair<Node*, double>> path_and_len = graph.Dijkstra(start, end);
    time_t time6 = clock();

    cout << "Dijkstra длина пути: " << path_and_len.size() << "\n";
    cout << "Dijkstra время: " << (double)(time6 - time5) / (double)(CLOCKS_PER_SEC) << "\n";

    cout << "\n";

    cout << "Astar\n";
    time_t time7 = clock();
    path_and_len = graph.Astar(start, end);
    time_t time8 = clock();

    cout << "Astar длина пути: " << path_and_len.size() << "\n";
    cout << "Astar время: " << (double)(time8 - time7) / (double)(CLOCKS_PER_SEC) << "\n";
    return 0;
}