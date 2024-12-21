#ifndef ALGORITHMS_H
#define ALGORITHMS_H
#include "graph.h"
#include <vector>
#include <queue>

std::vector<Node*> bfs(Node *start, Node *goal);

std::vector<Node*> dfs(Node* start, Node* goal);

std::vector<Node*> dijkstra(Graph& graph, Node* start, Node* goal);

std::vector<Node*> aStar(Graph& graph, Node* start, Node* goal);

#endif //ALGORITHMS_H
