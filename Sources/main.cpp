#include <iostream>

#include "Structures/Graph.h"

#include "AlgorithmSearchPath.h"

int main() {
    Graph graph;
    graph.ReadFromFile("../data/spb_graph.txt");

    const double startLat = 59.885145;
    const double startLon = 30.369008;
    const double endLat = 59.957238;
    const double endLon = 30.308108;

    Node* startNode = graph.FindClosestNode(startLon, startLat);
    Node* endNode = graph.FindClosestNode(endLon, endLat);

    std::vector<Node*> path;
    path = SearchBFS(startNode, endNode);
    path = SearchDFS(startNode, endNode);
    path = SearchDijkstra(graph, startNode, endNode);
    path = SearchAStar(graph, startNode, endNode);

    return 0;
}
