#include <sstream>
#include <iomanip>
#include <fstream>
#include <iostream>
#include <algorithm>

#include "Graph.h"

Graph::~Graph() {
    for (Node* node : Nodes) {
        delete node;
    }
}

Node* Graph::AddNode(double lon, double lat) {
    Node* node = new Node(lon, lat);
    Nodes.push_back(node);

    std::ostringstream keyStream;
    keyStream << std::fixed << std::setprecision(10) << lon << "," << lat;
    std::string key = keyStream.str();

    NodeMap[key] = node;
    return node;
}

Node* Graph::GetNode(double lon, double lat) {
    std::ostringstream keyStream;
    keyStream << std::fixed << std::setprecision(10) << lon << "," << lat;
    std::string key = keyStream.str();

    if (NodeMap.find(key) != NodeMap.end()) {
        return NodeMap[key];
    }

    return nullptr;
}

void Graph::ReadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[LOG] [ERROR] Failed opening file: " << path << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream lineStream(line);
        std::string parentData, edgesData;

        if (std::getline(lineStream, parentData, ':')) {
            double lon1, lat1;
            std::replace(parentData.begin(), parentData.end(), ',', ' ');
            std::istringstream parent_stream(parentData);
            if (!(parent_stream >> lon1 >> lat1)) {
                std::cerr << "[LOG] [ERROR] Error parsing the coordinates of the parent node: " << parentData << std::endl;
                continue;
            }

            Node* parentNode = GetNode(lon1, lat1);
            if (!parentNode) {
                parentNode = AddNode(lon1, lat1);
            }

            while (std::getline(lineStream, edgesData, ';')) {
                double lon2, lat2, weight;
                std::replace(edgesData.begin(), edgesData.end(), ',', ' ');
                std::istringstream edgeStream(edgesData);
                if (!(edgeStream >> lon2 >> lat2 >> weight)) {
                    std::cerr << "[LOG] [ERROR] Edge data parsing error: " << edgesData << std::endl;
                    continue;
                }

                Node* childNode = GetNode(lon2, lat2);
                if (!childNode) {
                    childNode = AddNode(lon2, lat2);
                }

                parentNode->Edges.emplace_back(childNode, weight);
                childNode->Edges.emplace_back(parentNode, weight);
            }
        }
    }

    file.close();
}

Node* Graph::FindClosestNode(double lon, double lat) const {
    double minDistance = 99999.0;
    Node* nodeFounded = nullptr;

    for (Node* node : Nodes) {
        double distance = std::sqrt(std::pow(node->Lat - lat, 2) + std::pow(node->Lon - lon, 2));
        if (distance < minDistance) {
            nodeFounded = node;
            minDistance = distance;
        }
    }

    return nodeFounded;
}
