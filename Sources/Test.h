#pragma once

#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>

#include "AlgorithmSearchPath.h"
#include "Structures/Graph.h"

void TestSearchBFS() {
    Graph graph;
    Node* node1 = graph.AddNode(0, 0);
    Node* node2 = graph.AddNode(1, 0);
    Node* node3 = graph.AddNode(0, 1);
    Node* node4 = graph.AddNode(1, 1);

    node1->Edges = {{node2, 1}, {node3, 1}};
    node2->Edges = {{node4, 1}};
    node3->Edges = {{node4, 1}};

    std::vector<Node*> result = SearchBFS(node1, node4);
    std::vector<Node*> expected = {node1, node2, node4};
    CU_ASSERT_EQUAL(result.size(), expected.size());
    for (size_t i = 0; i < result.size(); ++i) {
        CU_ASSERT_PTR_EQUAL(result[i], expected[i]);
    }
}

void TestSearchDFS() {
    Graph graph;
    Node* node1 = graph.AddNode(0, 0);
    Node* node2 = graph.AddNode(1, 0);
    Node* node3 = graph.AddNode(0, 1);
    Node* node4 = graph.AddNode(1, 1);

    node1->Edges = {{node2, 1}, {node3, 1}};
    node2->Edges = {{node4, 1}};
    node3->Edges = {{node4, 1}};

    std::vector<Node*> result = SearchDFS(node1, node4);
    std::vector<Node*> expected = {node1, node3, node4};
    CU_ASSERT_EQUAL(result.size(), expected.size());
    for (size_t i = 0; i < result.size(); ++i) {
        CU_ASSERT_PTR_EQUAL(result[i], expected[i]);
    }
}

void TestSearchDijkstra() {
    Graph graph;
    Node* node1 = graph.AddNode(0, 0);
    Node* node2 = graph.AddNode(1, 0);
    Node* node3 = graph.AddNode(0, 1);
    Node* node4 = graph.AddNode(1, 1);

    node1->Edges = {{node2, 1}, {node3, 3}};
    node2->Edges = {{node4, 1}};
    node3->Edges = {{node4, 1}};

    std::vector<Node*> result = SearchDijkstra(graph, node1, node4);
    std::vector<Node*> expected = {node1, node2, node4};
    CU_ASSERT_EQUAL(result.size(), expected.size());
    for (size_t i = 0; i < result.size(); ++i) {
        CU_ASSERT_PTR_EQUAL(result[i], expected[i]);
    }
}

void TestSearchAStar() {
    Graph graph;
    Node* node1 = graph.AddNode(0, 0);
    Node* node2 = graph.AddNode(1, 0);
    Node* node3 = graph.AddNode(0, 1);
    Node* node4 = graph.AddNode(1, 1);

    node1->Edges = {{node2, 1}, {node3, 3}};
    node2->Edges = {{node4, 1}};
    node3->Edges = {{node4, 1}};

    std::vector<Node*> result = SearchAStar(graph, node1, node4);
    std::vector<Node*> expected = {node1, node2, node4};
    CU_ASSERT_EQUAL(result.size(), expected.size());
    for (size_t i = 0; i < result.size(); ++i) {
        CU_ASSERT_PTR_EQUAL(result[i], expected[i]);
    }
}
