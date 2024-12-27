#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <queue>
#include <stack>
#include <unordered_map>
#include <limits>
#include <chrono>

struct Node {
    double longitude;
    double latitude;
    std::vector<std::pair<Node*, double>> neighborhood; 
};

class Graph {
public:
    void readGraphFromFile(const std::string& filename) {
        std::ifstream fileIn(filename);
        if (!fileIn.is_open()) {
            std::cerr << "Err while open file" << filename << std::endl;
            return;
        }

        std::string line;
        while (std::getline(fileIn, line)) {
            if (line.empty()) continue;
            std::stringstream lineStream(line);

            std::string nodeData;
            std::getline(lineStream, nodeData, ':');

            double lonPrimary, latPrimary;
            extractCoordinates(nodeData, lonPrimary, latPrimary);

            Node* mainNode = addOrFetchNode(lonPrimary, latPrimary);

            std::string neighborData;
            while (std::getline(lineStream, neighborData, ';')) {
                double lonSec, latSec, pathWeight;
                parseNeighborData(neighborData, lonSec, latSec, pathWeight);

                Node* neighborNode = addOrFetchNode(lonSec, latSec);
                mainNode->neighborhood.emplace_back(neighborNode, pathWeight);
            }
        }
        fileIn.close();
    }

    Node* locateClosestNode(double lat, double lon) {
        double minimalDistance = std::numeric_limits<double>::max();
        Node* closest = nullptr;

        for (auto* node : _allNodes) {
            double dist = std::sqrt(std::pow(node->latitude - lat, 2) +
                                    std::pow(node->longitude - lon, 2));
            if (dist < minimalDistance) {
                closest = node;
                minimalDistance = dist;
            }
        }
        return closest;
    }

    std::vector<Node*> bfs(Node* start, Node* target) {
        std::unordered_map<Node*, Node*> previous;
        std::queue<Node*> searchQueue;
        searchQueue.push(start);
        previous[start] = nullptr;

        while (!searchQueue.empty()) {
            Node* current = searchQueue.front();
            searchQueue.pop();

            if (current == target) {
                break;
            }

            for (auto& nbr : current->neighborhood) {
                if (!previous.count(nbr.first)) {
                    previous[nbr.first] = current;
                    searchQueue.push(nbr.first);
                }
            }
        }
        return buildPath(previous, start, target);
    }

    std::vector<Node*> dfs(Node* start, Node* target) {
        std::unordered_map<Node*, Node*> previous;
        std::stack<Node*> stackFront;
        stackFront.push(start);
        previous[start] = nullptr;

        while (!stackFront.empty()) {
            Node* current = stackFront.top();
            stackFront.pop();

            if (current == target) {
                break;
            }

            for (auto& nbr : current->neighborhood) {
                if (!previous.count(nbr.first)) {
                    previous[nbr.first] = current;
                    stackFront.push(nbr.first);
                }
            }
        }
        return buildPath(previous, start, target);
    }

    std::vector<Node*> dijkstra(Node* start, Node* target) {
        std::unordered_map<Node*, double> cost;
        std::unordered_map<Node*, Node*> previous;
        auto compare = [](auto& a, auto& b){return a.first > b.first;};
        std::priority_queue<std::pair<double, Node*>,
                            std::vector<std::pair<double, Node*>>,
                            decltype(compare)> frontier(compare);

        frontier.push({0.0, start});
        cost[start] = 0.0;
        previous[start] = nullptr;

        while (!frontier.empty()) {
            Node* current = frontier.top().second;
            frontier.pop();

            if (current == target) {
                break;
            }

            for (auto& nbr : current->neighborhood) {
                double newCost = cost[current] + nbr.second;
                if (!cost.count(nbr.first) || newCost < cost[nbr.first]) {
                    cost[nbr.first] = newCost;
                    previous[nbr.first] = current;
                    frontier.push({newCost, nbr.first});
                }
            }
        }
        return buildPath(previous, start, target);
    }

    std::vector<Node*> As(Node* start, Node* target) {
        std::unordered_map<Node*, double> cost;
        std::unordered_map<Node*, Node*> previous;
        auto compare = [](auto& a, auto& b){return a.first > b.first;};
        std::priority_queue<std::pair<double, Node*>,
                            std::vector<std::pair<double, Node*>>,
                            decltype(compare)> frontier(compare);

        frontier.push({0.0, start});
        cost[start] = 0.0;
        previous[start] = nullptr;

        while (!frontier.empty()) {
            Node* current = frontier.top().second;
            frontier.pop();

            if (current == target) {
                break;
            }

            for (auto& nbr : current->neighborhood) {
                double newCost = cost[current] + nbr.second;
                double h = heuristic(nbr.first, target);
                double priority = newCost + h;

                if (!cost.count(nbr.first) || newCost < cost[nbr.first]) {
                    cost[nbr.first] = newCost;
                    previous[nbr.first] = current;
                    frontier.push({priority, nbr.first});
                }
            }
        }
        return buildPath(previous, start, target);
    }

    template <typename Callable>
    void measureTime(Callable func, const std::string& label) {
        auto startPoint = std::chrono::high_resolution_clock::now();
        func();
        auto endPoint = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> totalTime = endPoint - startPoint;
        std::cout << label << ": " << totalTime.count() << " seconds" << std::endl;
    }

private:
    std::vector<Node*> buildPath(const std::unordered_map<Node*, Node*>& prev, Node* start, Node* goal) {
        std::vector<Node*> path;
        Node* current = goal;

        while (current != nullptr) {
            path.push_back(current);
            current = prev.at(current);
            if (current == nullptr) break;
        }
        std::reverse(path.begin(), path.end());
        return path;
    }

    double heuristic(Node* a, Node* b) {
        return std::sqrt(std::pow(a->latitude - b->latitude, 2) +
                         std::pow(a->longitude - b->longitude, 2));
    }

    void extractCoordinates(const std::string& text, double& lon, double& lat) {
        std::stringstream converter(text);
        std::string lonStr, latStr;
        std::getline(converter, lonStr, ',');
        std::getline(converter, latStr, ',');
        lon = std::stod(lonStr);
        lat = std::stod(latStr);
    }

    void parseNeighborData(const std::string& data, double& lon, double& lat, double& weight) {
        std::stringstream s(data);
        std::string sLon, sLat, sWeight;
        std::getline(s, sLon, ',');
        std::getline(s, sLat, ',');
        std::getline(s, sWeight, ',');
        lon = std::stod(sLon);
        lat = std::stod(sLat);
        weight = std::stod(sWeight);
    }

    std::string formKey(double lon, double lat) {
        return std::to_string(lon) + "," + std::to_string(lat);
    }

    Node* addOrFetchNode(double lon, double lat) {
        std::string uniqueKey = formKey(lon, lat);
        if (!_nodeLookup.count(uniqueKey)) {
            Node* freshNode = new Node{lon, lat, {}};
            _allNodes.push_back(freshNode);
            _nodeLookup[uniqueKey] = freshNode;
        }
        return _nodeLookup[uniqueKey];
    }

private:
    std::vector<Node*> _allNodes;
    std::unordered_map<std::string, Node*> _nodeLookup; 
};

int main() {
    Graph myGraph;
    myGraph.readGraphFromFile("./spb_graph.txt");

    double startLon = 30.3359683, startLat = 59.9250509; 
    double endLon   = 30.3357778, endLat   = 59.9251315;  

    Node* beginNode = myGraph.locateClosestNode(startLat, startLon);
    Node* finishNode = myGraph.locateClosestNode(endLat, endLon);

    if (beginNode && finishNode) {
        std::cout << "Closest nodes found:\n";
        std::cout << "Start Node: (" << beginNode->longitude << ", " << beginNode->latitude << ")\n";
        std::cout << "Goal Node:  (" << finishNode->longitude << ", " << finishNode->latitude << ")\n";

        myGraph.measureTime([&]() {
            auto path = myGraph.bfs(beginNode, finishNode);
            std::cout << "BFS path length: " << path.size() << std::endl;
        }, "BFS Execution Time");

        myGraph.measureTime([&]() {
            auto path = myGraph.dfs(beginNode, finishNode);
            std::cout << "DFS path length: " << path.size() << std::endl;
        }, "DFS Execution Time");

        myGraph.measureTime([&]() {
            auto path = myGraph.dijkstra(beginNode, finishNode);
            std::cout << "Dijkstra path length: " << path.size() << std::endl;
        }, "Dijkstra Execution Time");

        myGraph.measureTime([&]() {
            auto path = myGraph.As(beginNode, finishNode);
            std::cout << "A* path length: " << path.size() << std::endl;
        }, "A* Execution Time");
    } else {
        std::cerr << "Error: Unable to find suitable start or goal node." << std::endl;
    }

    return 0;
}
