#include <iostream>

#include "Structures/Graph.h"
#include "Test.h"
#include "AlgorithmSearchPath.h"

#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define CYAN    "\033[36m"

static void PrintTestResult(const CU_pSuite& suite) {
    const uint32_t failures = CU_get_number_of_failures();
    const uint32_t tests = CU_get_number_of_tests_run();
    const uint32_t passed = tests - failures;

    std::cout << CYAN << "----------------------------------------" << RESET << std::endl;
    std::cout << CYAN << "Recruitment Tests: " << suite->pName << RESET << std::endl;
    std::cout << "Total tests: " << tests << std::endl;
    std::cout << GREEN << "Successful: " << passed << RESET << std::endl;
    if (failures > 0) {
        std::cout << RED << "Failed: " << failures << RESET << std::endl;
    } else {
        std::cout << GREEN << "All tests have been successfully passed!" << RESET << std::endl;
    }
    std::cout << CYAN << "----------------------------------------" << RESET << std::endl;
}

#ifdef _WIN32
#include <windows.h>

static inline void EnableAnsiSupport() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;

    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;

    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#endif

int main() {
#ifdef _WIN32
    EnableAnsiSupport();
#endif
    int resultTest = 0;
#ifndef NDEBUG
    if (CUE_SUCCESS != CU_initialize_registry()) {
        return CU_get_error();
    }

    CU_pSuite suite = CU_add_suite("SearchAlgorithmsTestSuite", 0, 0);
    if (!suite) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if (!CU_add_test(suite, "TestSearchBFS", TestSearchBFS) ||
        !CU_add_test(suite, "TestSearchDFS", TestSearchDFS) ||
        !CU_add_test(suite, "TestSearchDijkstra", TestSearchDijkstra) ||
        !CU_add_test(suite, "TestSearchAStar", TestSearchAStar)) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    PrintTestResult(suite);
    CU_cleanup_registry();
    resultTest = CU_get_error();
#endif
    Graph graph;
    graph.ReadFromFile("../Data/spb_graph.txt");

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

    return resultTest;
}
