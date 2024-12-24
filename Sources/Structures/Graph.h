#pragma once

#include <vector>
#include <unordered_map>
#include <string>

struct Node {
    double Lon, Lat;
    std::vector<std::pair<Node*, double>> Edges;

    Node() {}
    Node(double lon, double lat): Lon(lon), Lat(lat) {}
};

struct Graph {
    std::vector<Node*> Nodes;
    std::unordered_map<std::string, Node*> NodeMap;

    Graph() = default;
    ~Graph();

    Node* AddNode(double lon, double lat);
    Node* GetNode(double lon, double lat);
    Node* FindClosestNode(double lon, double lat) const;

    void ReadFromFile(const std::string& path);
};