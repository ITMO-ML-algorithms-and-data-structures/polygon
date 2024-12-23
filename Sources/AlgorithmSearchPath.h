#pragma once

#include <queue>
#include <stack>

#include "Utils/Timer.h"

static std::vector<Node*> SearchBFS(Node* start, Node* end) {
    Timer timer("BFS");
    if (!start || !end) {
        return {};
    }

    std::queue<Node*> queue;
    std::unordered_map<Node*, Node*> from;
    std::unordered_map<Node*, bool> visited;

    queue.push(start);
    visited[start] = true;

    while (!queue.empty()) {
        Node* current = queue.front();
        queue.pop();

        if (current == end) {
            std::vector<Node*> path;
            for (Node* node = end; node != nullptr; node = from[node]) {
                path.push_back(node);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (const std::pair<Node*, double>& edge : current->Edges) {
            Node* neighbor = edge.first;
            if (!visited[neighbor]) {
                queue.push(neighbor);
                visited[neighbor] = true;
                from[neighbor] = current;
            }
        }
    }

    return {};
}

static std::vector<Node*> SearchDFS(Node* start, Node* end) {
    Timer timer("DFS");
    if (!start || !end) {
        return {};
    }

    std::unordered_map<Node*, bool> visited;
    std::unordered_map<Node*, Node*> from;
    std::stack<Node*> stack;

    stack.push(start);
    visited[start] = true;

    while (!stack.empty()) {
        Node* current = stack.top();
        stack.pop();

        if (current == end) {
            std::vector<Node*> path;
            for (Node* node = end; node != nullptr; node = from[node]) {
                path.push_back(node);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (const std::pair<Node*, double> edge : current->Edges) {
            Node* neighbor = edge.first;
            if (!visited[neighbor]) {
                stack.push(neighbor);
                visited[neighbor] = true;
                from[neighbor] = current;
            }
        }
    }

    return {};
}

static std::vector<Node*> SearchDijkstra(const Graph& graph, Node* start, Node* end) {
    Timer timer("Dijkstra");
    if (!start || !end) {
        return {};
    }

    std::unordered_map<Node*, double> distances;
    std::unordered_map<Node*, Node*> from;
    std::unordered_map<Node*, bool> visited;

    for (Node* node : graph.Nodes) {
        distances[node] = std::numeric_limits<double>::infinity();
    }
    distances[start] = 0.0;

    std::priority_queue<std::pair<double, Node*>, std::vector<std::pair<double, Node*>>, std::greater<>> pq;
    pq.emplace(0.0, start);

    while (!pq.empty()) {
        auto [currentDistance, currentNode] = pq.top();
        pq.pop();

        if (visited[currentNode]) {
            continue;
        }
        visited[currentNode] = true;

        if (currentNode == end) {
            std::vector<Node*> path;
            for (Node* node = end; node != nullptr; node = from[node]) {
                path.push_back(node);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (const std::pair<Node*, double> edge : currentNode->Edges) {
            Node* neighbor = edge.first;
            double weight = edge.second;

            double newDistance = currentDistance + weight;
            if (newDistance < distances[neighbor]) {
                distances[neighbor] = newDistance;
                from[neighbor] = currentNode;
                pq.emplace(newDistance, neighbor);
            }
        }
    }

    return {};
}

static std::vector<Node*> SearchAStar(const Graph& graph, Node* start, Node* end) {
    Timer timer("A*");
    if (!start || !end) {
        return {};
    }

    auto heuristic = [](Node* a, Node* b) -> double {
        return std::sqrt(std::pow(a->Lat - b->Lat, 2) + std::pow(a->Lon - b->Lon, 2));
    };

    std::unordered_map<Node*, double> gScore;
    std::unordered_map<Node*, double> fScore;
    std::unordered_map<Node*, Node*> from;

    for (Node* node : graph.Nodes) {
        gScore[node] = std::numeric_limits<double>::infinity();
        fScore[node] = std::numeric_limits<double>::infinity();
    }
    gScore[start] = 0.0;
    fScore[start] = heuristic(start, end);

    std::priority_queue<std::pair<double, Node*>, std::vector<std::pair<double, Node*>>, std::greater<>> pq;
    pq.emplace(fScore[start], start);

    while (!pq.empty()) {
        Node* current = pq.top().second;
        pq.pop();

        if (current == end) {
            std::vector<Node*> path;
            for (Node* node = end; node != nullptr; node = from[node]) {
                path.push_back(node);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (const std::pair<Node*, double> edge : current->Edges) {
            Node* neighbor = edge.first;
            double weight = edge.second;

            double tentativeGScore = gScore[current] + weight;
            if (tentativeGScore < gScore[neighbor]) {
                from[neighbor] = current;
                gScore[neighbor] = tentativeGScore;
                fScore[neighbor] = tentativeGScore + heuristic(neighbor, end);
                pq.emplace(fScore[neighbor], neighbor);
            }
        }
    }

    return {};
}