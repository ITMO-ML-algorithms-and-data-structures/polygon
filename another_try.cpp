// Подключение стандартных библиотек для работы с графами, потоками, структурами данных и математикой
#include <iostream> 
#include <unordered_map>
#include <vector> 
#include <stack> 
#include <queue> 
#include <cmath> 
#include <fstream> 
#include <sstream> 
#include <chrono> 
#include <cassert> 
#include <algorithm> /

using namespace std; 
struct GraphNode {
    double longitude, latitude; // Координаты узла графа (долгота и широта)
    // Операторы сравнения
    bool operator==(const GraphNode& other) const { return longitude == other.longitude && latitude == other.latitude; }
    // Проверка на равенство узлов
    bool operator!=(const GraphNode& other) const { return !(*this == other); }
    // Проверка на неравенство узлов
    bool operator<(const GraphNode& other) const { return longitude != other.longitude ? longitude < other.longitude : latitude < other.latitude; }
    // Лексикографическое сравнение узлов для сортировки
};


// Определение хеш-функции для узлов
namespace std {
    template <>
    struct hash<GraphNode> {
        size_t operator()(const GraphNode& node) const { return hash<double>{}(node.longitude) ^ hash<double>{}(node.latitude); }
        // Определение пользовательской хеш-функции для использования GraphNode в unordered_map
    };
}
struct Graph {
    unordered_map<GraphNode, vector<pair<GraphNode, double>>> adjacencyList;
    // Список смежности: для каждого узла хранится список пар (соседний узел, вес ребра)

    GraphNode findClosestNode(const GraphNode& targetNode) const {
        // Метод для поиска ближайшего узла к заданному узлу
        GraphNode closestNode = {0.0, 0.0}; // Инициализация ближайшего узла
        double minimumDistance = numeric_limits<double>::infinity(); // Инициализация минимального расстояния

        for (const auto& [currentNode, _] : adjacencyList) {
            // Проход по всем узлам в графе
            double distance = hypot(currentNode.longitude - targetNode.longitude, currentNode.latitude - targetNode.latitude);
            // Вычисление евклидова расстояния между узлами
            if (distance < minimumDistance) {
                // Если расстояние меньше текущего минимального, обновить ближайший узел
                minimumDistance = distance;
                closestNode = currentNode;
            }
        }

        return closestNode; // Вернуть ближайший узел
    }

    void clearGraph() {
        // Метод для очистки графа
        adjacencyList.clear(); // Очистка списка смежности
    }

    void parseGraphData(const string& inputData) {
        // Метод для парсинга графа из строки
        stringstream dataStream(inputData); // Поток для работы со строковыми данными
        string currentLine;

        while (getline(dataStream, currentLine)) {
            // Чтение строки из входного потока
            stringstream lineStream(currentLine); // Поток для работы с отдельной строкой
            double sourceLongitude, sourceLatitude, destinationLongitude, destinationLatitude, edgeWeight;
            char separator;

            if (lineStream >> sourceLongitude >> separator >> sourceLatitude && separator == ',' && lineStream.get() == ':') {
                // Чтение координат исходного узла
                GraphNode sourceNode{sourceLongitude, sourceLatitude};

                while (lineStream >> destinationLongitude >> separator >> destinationLatitude >> separator >> edgeWeight) {
                    // Чтение данных соседнего узла и веса ребра
                    GraphNode destinationNode{destinationLongitude, destinationLatitude};
                    adjacencyList[sourceNode].emplace_back(destinationNode, edgeWeight);  // Добавление ребра в список смежности
                    adjacencyList[destinationNode].emplace_back(sourceNode, edgeWeight);  // Добавление обратного ребра для неориентированного графа

                    if (!(lineStream >> separator) || separator != ';') {
                        // Проверка на завершение списка соседей
                        break;
                    }
                }
            }
        }
    }

    // Метод для выполнения поиска в ширину (BFS)
        pair<pair<double, int>, vector<GraphNode>> performBFS(GraphNode startNode, GraphNode goalNode) {
        queue<GraphNode> nodeQueue; // O(V) - очередь может содержать до V узлов
        unordered_map<GraphNode, bool> visitedNodes; // O(V) - карта посещённых узлов
        unordered_map<GraphNode, double> nodeDistances; // O(V) - карта расстояний для узлов
        unordered_map<GraphNode, GraphNode> parentNodes; // O(V) - карта родителей для восстановления пути

        nodeQueue.push(startNode); // O(1) - добавление в очередь
        visitedNodes[startNode] = true; // O(1) - отметка посещения узла
        nodeDistances[startNode] = 0.0; // O(1) - инициализация расстояния
        parentNodes[startNode] = startNode; // O(1) - запись родителя для начального узла

        while (!nodeQueue.empty()) { // O(V + E) - обработка всех узлов и рёбер
            GraphNode currentNode = nodeQueue.front(); // O(1) - доступ к первому элементу
            nodeQueue.pop(); // O(1) - удаление из очереди

            if (currentNode == goalNode) { // O(1) - проверка достижения цели
                vector<GraphNode> path; // O(1) - выделение памяти под путь
                for (GraphNode currentPathNode = goalNode; currentPathNode != startNode; currentPathNode = parentNodes[currentPathNode]) 
                    path.push_back(currentPathNode); // O(V) - восстановление пути
                path.push_back(startNode); // O(1) - добавление стартового узла
                reverse(path.begin(), path.end()); // O(V) - разворот пути
                return {{nodeDistances[goalNode], static_cast<int>(path.size()) - 1}, path}; // O(1)
            }

            for (const auto& [neighborNode, edgeWeight] : adjacencyList[currentNode]) { // O(E) - обход соседей
                if (!visitedNodes[neighborNode]) { // O(1) - проверка посещённости  
                // Если соседний узел не посещён
                    visitedNodes[neighborNode] = true; // O(1) - отметка посещения
                    nodeDistances[neighborNode] = nodeDistances[currentNode] + edgeWeight; // O(1) - обновление расстояния
                    parentNodes[neighborNode] = currentNode; // O(1) - сохранение родителя
                    nodeQueue.push(neighborNode); // O(1) - добавление в очередь
                }
            }
        }

        return {{numeric_limits<double>::infinity(), 0}, {}}; // O(1) - результат при отсутствии пути
    }

    // Метод для выполнения поиска в глубину (DFS)
    pair<pair<double, int>, vector<GraphNode>> performDFS(GraphNode startNode, GraphNode goalNode) {
    stack<GraphNode> nodeStack; // O(V) - стек может содержать до V узлов
    unordered_map<GraphNode, bool> visitedNodes; // O(V) - карта посещённых узлов
    unordered_map<GraphNode, double> nodeDistances; // O(V) - карта расстояний
    unordered_map<GraphNode, GraphNode> parentNodes; // O(V) - карта родителей

    nodeStack.push(startNode); // O(1) - добавление в стек
    visitedNodes[startNode] = true; // O(1) - отметка посещения узла
    nodeDistances[startNode] = 0.0; // O(1) - инициализация расстояния
    parentNodes[startNode] = startNode; // O(1) - запись родителя

    while (!nodeStack.empty()) { // O(V + E) - обработка всех узлов и рёбер
        GraphNode currentNode = nodeStack.top(); // O(1) - доступ к верхнему элементу
        nodeStack.pop(); // O(1) - удаление из стека

        if (currentNode == goalNode) { // O(1) - проверка достижения цели
            vector<GraphNode> path; // O(1) - выделение памяти под путь
            for (GraphNode currentPathNode = goalNode; currentPathNode != startNode; currentPathNode = parentNodes[currentPathNode]) 
                path.push_back(currentPathNode); // O(V) - восстановление пути
            path.push_back(startNode); // O(1) - добавление стартового узла
            reverse(path.begin(), path.end()); // O(V) - разворот пути
            return {{nodeDistances[goalNode], static_cast<int>(path.size()) - 1}, path}; // O(1)
        }

        for (const auto& [neighborNode, edgeWeight] : adjacencyList[currentNode]) { // O(E) - обход соседей
            if (!visitedNodes[neighborNode]) { // O(1) - проверка посещённости
                visitedNodes[neighborNode] = true; // O(1) - отметка посещения
                nodeDistances[neighborNode] = nodeDistances[currentNode] + edgeWeight; // O(1) - обновление расстояния
                parentNodes[neighborNode] = currentNode; // O(1) - сохранение родителя
                nodeStack.push(neighborNode); // O(1) - добавление в стек
            }
        }
    }

    return {{numeric_limits<double>::infinity(), 0}, {}}; // O(1) - результат при отсутствии пути
    }
    // Алгоритм Дейкстры
    pair<pair<double, int>, vector<GraphNode>> performDijkstra(GraphNode startNode, GraphNode goalNode) {
    priority_queue<pair<double, GraphNode>, vector<pair<double, GraphNode>>, greater<>> priorityQueue; // O(V) - очередь с приоритетом
    unordered_map<GraphNode, double> nodeDistances; // O(V) - карта расстояний
    unordered_map<GraphNode, bool> visitedNodes; // O(V) - карта посещённых узлов
    unordered_map<GraphNode, GraphNode> parentNodes; // O(V) - карта родителей

    for (const auto& [graphNode, _] : adjacencyList) { // O(V) - инициализация расстояний
        nodeDistances[graphNode] = numeric_limits<double>::infinity(); // O(1) для каждой итерации
    }

    nodeDistances[startNode] = 0.0; // O(1) - установка начального расстояния
    priorityQueue.push({0.0, startNode}); // O(log V) - добавление в очередь
    parentNodes[startNode] = startNode; // O(1) - запись родителя

    while (!priorityQueue.empty()) { // O((V + E) log V) - обработка всех узлов и рёбер
        auto [currentDistance, currentNode] = priorityQueue.top(); // O(1) - доступ к минимальному элементу
        priorityQueue.pop(); // O(log V) - удаление из очереди

        if (currentNode == goalNode) { // O(1) - проверка достижения цели
            vector<GraphNode> path; // O(1) - выделение памяти под путь
            int edgeCount = 1; // O(1)
            for (GraphNode currentPathNode = goalNode; currentPathNode != startNode; currentPathNode = parentNodes[currentPathNode]) {
                path.push_back(currentPathNode); // O(V) - восстановление пути
                edgeCount++; // O(1)
            }
            path.push_back(startNode); // O(1) - добавление стартового узла
            reverse(path.begin(), path.end()); // O(V) - разворот пути
            return {{currentDistance, edgeCount}, path}; // O(1)
        }

        if (visitedNodes[currentNode]) continue; // O(1) - пропуск посещённого узла
        visitedNodes[currentNode] = true; // O(1) - отметка посещения

        for (const auto& [neighborNode, edgeWeight] : adjacencyList[currentNode]) { // O(E) - обход соседей
            double newDistance = currentDistance + edgeWeight; // O(1) - вычисление нового расстояния
            if (newDistance < nodeDistances[neighborNode]) { // O(1) - сравнение расстояний
                nodeDistances[neighborNode] = newDistance; // O(1) - обновление расстояния
                parentNodes[neighborNode] = currentNode; // O(1) - сохранение родителя
                priorityQueue.push({newDistance, neighborNode}); // O(log V) - добавление в очередь
            }
        }
    }

    return {{numeric_limits<double>::infinity(), 0}, {}}; // O(1) - результат при отсутствии пути
    }

    // Метод для вычисления эвристики
double calculateHeuristic(GraphNode startNode, GraphNode goalNode) {
    return hypot(startNode.longitude - goalNode.longitude, startNode.latitude - goalNode.latitude); 
    // O(1) - вычисление евклидова расстояния между узлами
}

    // Метод для выполнения алгоритма A*
    pair<pair<double, int>, vector<GraphNode>> performAStar(GraphNode startNode, GraphNode goalNode) {
    priority_queue<pair<double, GraphNode>, vector<pair<double, GraphNode>>, greater<>> priorityQueue; 
    // O(V) - очередь с приоритетом для хранения узлов с их оценками

    unordered_map<GraphNode, double> gScore, fScore; 
    // O(V) - карты оценок: минимальная стоимость пути и комбинированная оценка (стоимость + эвристика)

    unordered_map<GraphNode, GraphNode> parentNodes; 
    // O(V) - карта родителей для восстановления пути

    for (const auto& [graphNode, _] : adjacencyList) { 
        gScore[graphNode] = numeric_limits<double>::infinity(); // O(1) для каждого узла
        fScore[graphNode] = numeric_limits<double>::infinity(); // O(1) для каждого узла
        // Инициализация оценок для всех узлов - O(V)
    }

    gScore[startNode] = 0.0; // O(1) - начальная стоимость пути
    fScore[startNode] = calculateHeuristic(startNode, goalNode); // O(1) - вычисление начальной эвристики
    parentNodes[startNode] = startNode; // O(1) - начальная точка не имеет родителя
    priorityQueue.push({fScore[startNode], startNode}); // O(log V) - добавление стартового узла в очередь

    while (!priorityQueue.empty()) { // O((V + E) log V) - обработка всех узлов и рёбер
        auto [currentFScore, currentNode] = priorityQueue.top(); // O(1) - доступ к узлу с минимальным fScore
        priorityQueue.pop(); // O(log V) - удаление узла с минимальным fScore

        if (currentNode == goalNode) { // O(1) - проверка, достигли ли мы цели
            vector<GraphNode> path; // O(1) - выделение памяти для пути
            int edgeCount = 1; // O(1) - счётчик рёбер

            for (GraphNode currentPathNode = goalNode; currentPathNode != startNode; 
                 currentPathNode = parentNodes[currentPathNode]) {
                path.push_back(currentPathNode); // O(V) - восстановление пути от цели к старту
                edgeCount++; // O(1) - подсчёт рёбер
            }

            path.push_back(startNode); // O(1) - добавление стартового узла в путь
            reverse(path.begin(), path.end()); // O(V) - разворот пути
            return {{gScore[currentNode], edgeCount}, path}; // O(1) - возвращение результата
        }

        for (const auto& [neighborNode, edgeWeight] : adjacencyList[currentNode]) { // O(E) - обход соседей
            double tentativeGScore = gScore[currentNode] + edgeWeight; // O(1) - подсчёт нового gScore
            if (tentativeGScore < gScore[neighborNode]) { // O(1) - проверка, улучшился ли путь
                gScore[neighborNode] = tentativeGScore; // O(1) - обновление gScore
                fScore[neighborNode] = tentativeGScore + calculateHeuristic(neighborNode, goalNode); 
                // O(1) - вычисление нового fScore
                parentNodes[neighborNode] = currentNode; // O(1) - сохранение родителя
                priorityQueue.push({fScore[neighborNode], neighborNode}); // O(log V) - добавление узла в очередь
            }
        }
    }

    return {{numeric_limits<double>::infinity(), 0}, {}}; // O(1) - возвращение результата при отсутствии пути
    }

};


void runTests() {
    Graph graph; // Создание объекта графа
    // Тест 1: Простой связный граф
    string data1 = R"(
        1.0,1.0:2.0,2.0,1.0;
        2.0,2.0:3.0,3.0,1.0;
        3.0,3.0:4.0,4.0,1.0;
    )"; 
    // Описание простого графа в строковом формате
    graph.parseGraphData(data1); // Парсинг данных графа
    GraphNode start1{1.0, 1.0}; // Начальная вершина
    GraphNode goal1{4.0, 4.0}; // Целевая вершина
    auto result1 = graph.performBFS(start1, goal1); // Выполнение BFS
    assert(result1.first.first == 3.0); // Проверка результата
    cout << "Test 1 passed: BFS distance is " << result1.first.first << "\n"; // Вывод результата теста

    graph.clearGraph(); // Очистка графа перед следующим тестом
    // Тест 2: Циклический граф
    string data3 = R"(
        1.0,1.0:2.0,2.0,1.0;
        2.0,2.0:3.0,3.0,1.0;
        3.0,3.0:1.0,1.0,1.0;
    )"; 
    // Описание графа с циклом
    graph.parseGraphData(data3); // Парсинг данных графа
    GraphNode start3{1.0, 1.0}; // Начальная вершина
    GraphNode goal3{3.0, 3.0}; // Целевая вершина
    assert(graph.performBFS(start3, goal3).first.first == 1.0); // Проверка BFS
    assert(graph.performDFS(start3, goal3).first.first == 1.0); // Проверка DFS
    assert(graph.performDijkstra(start3, goal3).first.first == 1.0); // Проверка Dijkstra
    assert(graph.performAStar(start3, goal3).first.first == 1.0); // Проверка A*
    cout << "Test 2 passed: All algorithms correctly handled the cyclic graph\n"; // Вывод результата теста

    graph.clearGraph(); // Очистка графа перед следующим тестом

    // Тест 3: Несвязный граф
    string data2 = R"(
        1.0,1.0:2.0,2.0,1.0;
        3.0,3.0:4.0,4.0,1.0;
    )"; 
    // Описание несвязного графа
    graph.parseGraphData(data2); // Парсинг данных графа
    GraphNode start2{1.0, 1.0}; // Начальная вершина
    GraphNode goal2{4.0, 4.0}; // Целевая вершина
    auto result2 = graph.performBFS(start2, goal2); // Выполнение BFS
    assert(result2.first.first == numeric_limits<double>::infinity()); // Проверка, что путь недостижим
    cout << "Test 3 passed: BFS returned infinity for disconnected nodes\n"; // Вывод результата теста

    cout << "All tests passed!" << endl; // Сообщение об успешном прохождении всех тестов
}


void test_file() {
    Graph graph; // Создание объекта графа
    ifstream inputFile("C:/Users/Alinka/Desktop/itmo_codes/graph.txt"); 
    // Открытие файла с данными графа
    if (!inputFile.is_open()) {
        // Проверка, удалось ли открыть файл
        cerr << "Ошибка: файл не удалось открыть!" << endl; 
        // Вывод сообщения об ошибке
        return; 
        // Завершение функции
    }
    stringstream buffer; 
    buffer << inputFile.rdbuf(); 
    // Загрузка содержимого файла в строковый поток
    string data = buffer.str(); 
    // Преобразование данных в строку
    graph.parseGraphData(data); 
    // Парсинг данных графа
    GraphNode start{1.0, 1.0}; 
    // Установка начальной вершины
    GraphNode goal{5.0, 5.0}; 
    // Установка целевой вершины

    // Лямбда-функция для проверки корректности алгоритмов
    auto checkResult = [&](const string& algorithmName, auto algorithmFunction) {
        auto result = algorithmFunction(start, goal); 
        // Выполнение алгоритма
        assert(result.first.first == 6.0); 
        // Проверка результата (ожидаемое расстояние = 6.0)
        cout << algorithmName << " путь: ";
        // Вывод названия алгоритма
        for (const auto& node : result.second) {
            cout << "(" << node.longitude << ", " << node.latitude << ") "; 
            // Вывод пути
        }
        cout << endl;
    };

    // Проверка всех алгоритмов
    checkResult("BFS", [&](auto s, auto g) { return graph.performBFS(s, g); });
    checkResult("DFS", [&](auto s, auto g) { return graph.performDFS(s, g); });
    checkResult("Dijkstra", [&](auto s, auto g) { return graph.performDijkstra(s, g); });
    checkResult("A*", [&](auto s, auto g) { return graph.performAStar(s, g); });

    // Лямбда-функция для измерения времени выполнения алгоритмов
    auto measurePerformance = [&](const string& algorithmName, auto algorithmFunction) {
        auto startTime = chrono::high_resolution_clock::now(); 
        // Начало замера времени
        auto result = algorithmFunction(start, goal); 
        // Выполнение алгоритма
        auto endTime = chrono::high_resolution_clock::now(); 
        // Окончание замера времени
        cout << algorithmName << " время: "
             << chrono::duration_cast<chrono::microseconds>(endTime - startTime).count() 
             << "ms" << endl; 
        // Вывод времени выполнения
    };

    // Замер времени выполнения всех алгоритмов
    measurePerformance("Dijkstra", [&](auto s, auto g) { return graph.performDijkstra(s, g); });
    measurePerformance("DFS", [&](auto s, auto g) { return graph.performDFS(s, g); });
    measurePerformance("A*", [&](auto s, auto g) { return graph.performAStar(s, g); });
    measurePerformance("BFS", [&](auto s, auto g) { return graph.performBFS(s, g); });
    cout << "Файловые тесты прошли" << endl; 
    // Вывод сообщения об успешном завершении тестов
}

int main() {
    runTests(); // Запуск тестов на корректность алгоритмов
    test_file(); // Тестирование алгоритмов с данными из файла
    Graph graph;
    ifstream inputFile("C:/Users/Alinka/Desktop/itmo_codes/spb_graph.txt"); 
    // Открытие файла с данными графа Санкт-Петербурга
    if (!inputFile.is_open()) {
        // Проверка на успешное открытие файла
        cerr << "Ошибка: файл не удалось открыть!" << endl;
        return 1; // Завершение программы при ошибке
    }
    stringstream buffer;
    buffer << inputFile.rdbuf(); 
    // Считывание содержимого файла в строку
    string data = buffer.str();
    graph.parseGraphData(data); 
    // Парсинг данных графа

    // Задание стартовой и целевой вершин (координаты в формате широта/долгота)
    GraphNode start{30.349411, 59.855376}; // Стартовая точка
    GraphNode goal{30.308108, 59.957238}; // Целевая точка

    // Лямбда-функция для замера времени выполнения алгоритма
    auto measureTime = [&](const string& algorithmName, auto algorithmFunction) {
        auto startTime = chrono::high_resolution_clock::now(); 
        // Начало замера времени
        auto result = algorithmFunction(graph.findClosestNode(start), graph.findClosestNode(goal)); 
        // Выполнение алгоритма
        auto endTime = chrono::high_resolution_clock::now(); 
        // Окончание замера времени
        cout << algorithmName << " Time: "
             << chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count() / 1000.0 
             << "s" << endl; 
        // Вывод времени выполнения
    };
    // Выполнение алгоритмов поиска пути
    measureTime("BFS", [&](auto s, auto g) { return graph.performBFS(s, g); });
    measureTime("DFS", [&](auto s, auto g) { return graph.performDFS(s, g); });
    measureTime("Dijkstra", [&](auto s, auto g) { return graph.performDijkstra(s, g); });
    measureTime("A*", [&](auto s, auto g) { return graph.performAStar(s, g); });
    return 0; // Завершение программы
}


