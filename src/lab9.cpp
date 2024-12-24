#include <iostream>
#include <chrono>

#include "graph.cpp"
#include "utils.cpp"

#include "algs/bfs.cpp"
#include "algs/dfs.cpp"
#include "algs/dijkstra.cpp"
#include "algs/astar.cpp"


/*
 ATTENTION! перед работай закинуть spb_graph.txt в polygon/src/resources
*/
int main() {
    std::unordered_map<Coordinate, Node*> nodes = {};

    std::cout << "щас посмотрим...\n";

    auto timeStart = std::chrono::high_resolution_clock::now();
    {
        size_t count = readGraphFromFile("polygon/src/resources/spb_graph.txt", nodes);
        std::cout << "готово. граф занимает "
            << calculateMemoryUsage(nodes) / 1000000 << " mb.\n на "
            << count << " элементов\n";
    }
    auto timeEnd = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> timeElapsed = timeEnd - timeStart;
    std::cout << "посчиталось за " << timeElapsed.count() << " секунд \n=\t=\t=\t=\t=\n";
    
    Node* start;
    Node* end;

    timeStart = std::chrono::high_resolution_clock::now();
    {
        // start   : lat59.923149° lon30.336905° // хаха я тут живу
        // end_gk  : lat59.957594° lon30.307873° // хаха я тут учусь
        // endlomo : lat59.927194° lon30.339075° // хаха я тут учусь и жиу
        start = findClosestNode(nodes, 59.923149, 30.336905);
        Node* endgk = findClosestNode(nodes, 59.957594, 30.307873);
        Node* endlomo = findClosestNode(nodes, 59.927194, 30.339075);
        // end = endlomo;
        end = endgk;
        std::cout << "вот ближайшие ноды:\n  start: "
                            << start->toString()
                            << "\n  end:   " 
                            << end->toString()
                            << "\n";
    }
    timeEnd = std::chrono::high_resolution_clock::now();
    timeElapsed = timeEnd - timeStart;
    std::cout << "посчиталось за " << timeElapsed.count() << " секунд \n=\t=\t=\t=\t=\n";
    
    size_t nds;
    timeStart = std::chrono::high_resolution_clock::now();
    {
        std::cout << "сейчас считаем дфс всего графа\n";
        nds = dfs(nodes, start);
    }
    timeEnd = std::chrono::high_resolution_clock::now();
    timeElapsed = timeEnd - timeStart;
    std::cout << "всего насчитал:" << nds << "\n";

    std::cout << "посчиталось за " << timeElapsed.count() << " секунд \n=\t=\t=\t=\t=\n";

    timeStart = std::chrono::high_resolution_clock::now();
    {
        std::cout << "сейчас считаем бфс всего графа\n";
        nds = bfs(nodes, start);
    }
    timeEnd = std::chrono::high_resolution_clock::now();
    timeElapsed = timeEnd - timeStart;
    std::cout << "всего насчитал:" << nds << "\n";
    std::cout << "посчиталось за " << timeElapsed.count() << " секунд \n=\t=\t=\t=\t=\n";


    timeStart = std::chrono::high_resolution_clock::now();
    {
        std::cout << "сейчас считаем дейкстрой путь от START до END\n";
        std::vector<Node*> path = dijkstra(nodes, start, end);
        std::cout << "длинна пути: " << path.size() << "\n";
        for (const Node* p : path) {
            std::cout <<  p->toString() << " ~> ";
        } std::cout << "\n";
        // for (int i=0; i<path.size(); i++) {
        //     for (int j=0; j<i; j++) {
        //         std::cout<< " ";
        //     } std::cout << path[i]->toString() << " ~>\n";
        // }
    }
    timeEnd = std::chrono::high_resolution_clock::now();
    timeElapsed = timeEnd - timeStart;
    std::cout << "посчиталось за " << timeElapsed.count() << " секунд \n=\t=\t=\t=\t=\n";


    return 0;
}