#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>
#include <chrono>
#include <climits>
#include <fstream>
#include <string>

// Функция сортировки коктейльным встряхиванием (Cocktail Shaker Sort)
void cocktailShakerSort(std::vector<int>& arr) {
    bool swapped = true; // O(1) - флаг для отслеживания обменов
    int start = 0; // O(1) - начало рассматриваемого диапазона
    size_t end = arr.size() - 1; // O(1) - конец рассматриваемого диапазона

    // Внешний цикл, выполняется, пока есть обмены
    while (swapped) { // O(n) в лучшем случае, O(n^2) в худшем случае
        swapped = false; // O(1) - сброс флага перед новым проходом

        // Прямой проход: от начала к концу
        for (int i = start; i < end; i++) { // O(n)
            // Если текущий элемент больше следующего, меняем их местами
            if (arr[i] > arr[i + 1]) { // O(1) - сравнение
                std::swap(arr[i], arr[i + 1]); // O(1) - обмен элементов
                swapped = true; // O(1) - установление флага, что был обмен
            }
        }
        if (!swapped) break; // O(1) - проверка флага

        end--; // O(1) - уменьшаем конец диапазона

        swapped = false; // O(1) - сброс флага для обратного прохода

        // Обратный проход: от конца к началу
        for (int i = end; i > start; --i) { // O(n)
            // Если текущий элемент меньше предыдущего, меняем их местами
            if (arr[i] < arr[i - 1]) { // O(1) - сравнение
                std::swap(arr[i], arr[i - 1]); // O(1) - обмен элементов
                swapped = true; // O(1) - установление флага, что был обмен
            }
        }
        start++; // O(1) - увеличиваем начало диапазона
    }
}

/*
  Временная сложность:
  - В худшем случае (обратный порядок): O(n^2), так как каждый элемент может быть перемещен
    во время каждого прохода.
  - В лучшем случае (уже отсортированный массив): O(n) за один проход без обменов.
  - В среднем случае: O(n^2), учитывая, что массив случайно перемешан.

  Пространственная сложность: O(1), используется только несколько переменных для хранения
  текущего состояния и флагов.
*/

// Функция для перестройки поддерева в кучу (heap)
void heapify(std::vector<int>& arr, int n, int i) {
    int largest = i; // O(1) — инициализация корня как самого большого элемента
    int left = 2 * i + 1; // O(1) — индекс левого дочернего элемента
    int right = 2 * i + 2; // O(1) — индекс правого дочернего элемента

    // Проверяем, если левый дочерний элемент больше корня
    if (left < n && arr[left] > arr[largest]) { // O(1)
        largest = left; // O(1)
    }

    // Проверяем, если правый дочерний элемент больше текущего самого большого элемента
    if (right < n && arr[right] > arr[largest]) { // O(1)
        largest = right; // O(1)
    }

    // Если самый большой элемент не корень, меняем местами
    if (largest != i) { // O(1)
        std::swap(arr[i], arr[largest]); // O(1) - обмен значениями
        heapify(arr, n, largest); // O(log n) - рекурсивный вызов
    }
}

/*
  Временная сложность heapify:
  - O(log n) в среднем и худшем случае, так как может быть выполнено до log(n) рекурсивных вызовов
  - O(1) в лучшем случае, если элементы уже расположены правильно (например, когда самый большой элемент является корнем)

  Пространственная сложность: O(1) — используется лишь несколько переменных для хранения состояния.
*/

void heapSort(std::vector<int>& arr) {
    size_t n = arr.size(); // O(1) — получаем размер массива

    // Построение кучи (перестройка массива в max-heap)
    for (int i = n / 2 - 1; i >= 0; i--) { // O(n)
        heapify(arr, n, i); // O(log n)
    }
    // Один за другим извлекаем элементы из кучи
    for (int i = n - 1; i >= 0; i--) { // O(n)
        // Перемещаем текущий корень (максимальный элемент) в конец
        std::swap(arr[0], arr[i]); // O(1)
        heapify(arr, i, 0); // O(log n)
    }
}

/*
  Временная сложность heapSort:
  - O(n log n) в худшем и среднем случае, так как построение кучи (n/2 вызовов heapify)
    занимает O(n) и каждая перестройка биов составляет O(log n).
  - O(n log n) в лучшем случае (уже отсортирована), так как нужно пройти все элементы.

  Пространственная сложность: O(1) — не используются дополнительные массивы.
*/

// Функция для сортировки по карманам (Pigeonhole Sort)
void pigeonholeSort(std::vector<int>& arr) {
    size_t n = arr.size(); // O(1) — получаем размер массива
    if (n <= 0) return; // O(1) — если массив пуст, выходим

    // Находим минимальное и максимальное значения в массиве
    int min_value = *std::min_element(arr.begin(), arr.end()); // O(n) — нахождение минимального элемента
    int max_value = *std::max_element(arr.begin(), arr.end()); // O(n) — нахождение максимального элемента

    int range = max_value - min_value + 1; // O(1) — диапазон значений
    std::vector<std::vector<int>> pigeonholes(range); // O(range) — создание вектора карманов

    // Размещаем элементы в соответствующие карманы
    for (int i = 0; i < n; i++) { // O(n)
        pigeonholes[arr[i] - min_value].push_back(arr[i]); // O(1)
    }

    // Собираем элементы обратно в исходный массив
    int index = 0; // O(1)
    for (int i = 0; i < range; i++) { // O(range)
        for (int j = 0; j < pigeonholes[i].size(); j++) { // O(k), где k — количество элементов в кармане
            arr[index] = pigeonholes[i][j]; // O(1)
            index++; // O(1)
        }
    }
}

/*
  Временная сложность:
  - O(n) для поиска минимального и максимального элемента.
  - O(n + range) для размещения элементов в карманы и сбора их обратно.
  - В общем случае: O(n + range), где n — количество элементов, а range — диапазон значений.
  - Если элементы имеют большой диапазон, может потребоваться много памяти, но незначительное количество операций.

  Пространственная сложность: O(range), поскольку мы создаем массив карманов, который зависит от диапазона возможных значений.
*/

void printArray(const std::vector<int>& arr) {
    for (int num : arr) { // O(n)
        std::cout << num << " "; // O(1)
    }
    std::cout << std::endl; // O(1)
}

// Универсальная функция для тестирования любой сортировки
void runTests(void (*sortFunction)(std::vector<int>&)) {
    // Тест: лучший случай
    {
        std::vector<int> arr = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        std::vector<int> expected = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 }; // O(n)
        std::cout << "Исходный массив (лучший случай): ";
        printArray(arr);
        sortFunction(arr);
        assert(arr == expected); // O(n)
        std::cout << "Отсортированный массив: ";
        printArray(arr);
        std::cout << "Тест 1 (Лучший случай) прошел." << std::endl << std::endl;
    }

    // Тест: средний случай
    {
        std::vector<int> arr = { 8, 3, 5, 2, 7, 1, 4, 6 };
        std::vector<int> expected = { 1, 2, 3, 4, 5, 6, 7, 8 }; // O(n)
        std::cout << "Исходный массив (средний случай): ";
        printArray(arr);
        sortFunction(arr);
        assert(arr == expected); // O(n)
        std::cout << "Отсортированный массив: ";
        printArray(arr);
        std::cout << "Тест 2 (Средний случай) прошел." << std::endl << std::endl;
    }

    // Тест: худший случай
    {
        std::vector<int> arr = { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
        std::vector<int> expected = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 }; // O(n)
        std::cout << "Исходный массив (худший случай): ";
        printArray(arr);
        sortFunction(arr);
        assert(arr == expected); // O(n)
        std::cout << "Отсортированный массив: ";
        printArray(arr);
        std::cout << "Тест 3 (Худший случай) прошел." << std::endl << std::endl;
    }

    std::cout << "Все тесты пройдены!" << std::endl;
}

// Структура для хранения результатов сортировки
struct SortResult {
    std::string algorithm; // Название алгоритма
    size_t arraySize;      // Размер массива
    double elapsedTime;    // Время сортировки
};


//// Функция для чтения данных из файла
//std::vector<int> readFile(const std::string& filename) {
//    std::ifstream file(filename);
//    std::vector<int> data;
//    int value;
//
//    // Проверяем, открылся ли файл
//    if (!file.is_open()) {
//        std::cerr << "Ошибка при открытии файла: " << filename << std::endl;
//        return data; // Возвращаем пустой вектор в случае ошибки
//    }
//
//    // Чтение значений из файла
//    while (file >> value) {
//        data.push_back(value);
//    }
//
//    file.close(); // Закрываем файл
//    return data; // Возвращаем вектор данных
//}
//
//// Тестирование времени для всех трех сортировок
//void Test_time(const std::vector<std::string>& filenames,
//    std::vector<double>& timeCocktail,
//    std::vector<double>& timeHeap,
//    std::vector<double>& timePigeonhole) {
//    for (const std::string& filename : filenames) {
//        // Читаем данные из файла
//        std::vector<int> data = readFile(filename);
//
//        if (data.empty()) continue; // Пропустить пустой вектор
//
//        // Измеряем время сортировки коктейльным встряхиванием
//        auto start = std::chrono::high_resolution_clock::now();
//        cocktailShakerSort(data);
//        auto end = std::chrono::high_resolution_clock::now();
//        std::chrono::duration<double> elapsed = end - start;
//        timeCocktail.push_back(elapsed.count());
//
//        // Читаем данные снова для следующей сортировки
//        data = readFile(filename);
//
//        // Измеряем время сортировки кучей
//        start = std::chrono::high_resolution_clock::now();
//        heapSort(data);
//        end = std::chrono::high_resolution_clock::now();
//        elapsed = end - start;
//        timeHeap.push_back(elapsed.count());
//
//        // Читаем данные снова для следующей сортировки
//        data = readFile(filename);
//
//        // Измеряем время сортировки по карманам
//        start = std::chrono::high_resolution_clock::now();
//        pigeonholeSort(data);
//        end = std::chrono::high_resolution_clock::now();
//        elapsed = end - start;
//        timePigeonhole.push_back(elapsed.count());
//    }
//}
//
//// Функция для записи времени в файл
//void writeTimesToFile(const std::string& filename,
//    const std::vector<double>& times) {
//    std::ofstream outFile(filename);
//    if (!outFile.is_open()) {
//        std::cerr << "Ошибка при открытии файла для записи: " << filename << std::endl;
//        return;
//    }
//
//    // Запись каждого времени на новой строке
//    for (const double& time : times) {
//        outFile << time << std::endl;
//    }
//
//    outFile.close(); // Закрываем файл
//}
//
//int main() {
//    setlocale(LC_ALL, "Ru");
//
//    // Файлы для тестирования на массиве длиной 10^4
//    std::cout << "Тестирование на массиве длиной 10^4:" << std::endl;
//    std::vector<std::string> box_plot_files_10e4;
//    for (int i = 0; i < 50; i++) {
//        box_plot_files_10e4.push_back("file_boxplot_10e4/file_" + std::to_string(i) + ".txt");
//    }
//
//    // Векторы для хранения времени выполнения сортировок
//    std::vector<double> timeCocktail_10e4;
//    std::vector<double> timeHeap_10e4;
//    std::vector<double> timePigeonhole_10e4;
//
//    // Запускаем тесты
//    Test_time(box_plot_files_10e4, timeCocktail_10e4, timeHeap_10e4, timePigeonhole_10e4);
//
//    // Записываем времена в файл
//    writeTimesToFile("times_10e4.txt", timeCocktail_10e4);
//    writeTimesToFile("times_10e4_heap.txt", timeHeap_10e4);
//    writeTimesToFile("times_10e4_pigeonhole.txt", timePigeonhole_10e4);
//
//    // Файлы для тестирования на массиве длиной 10^5
//    std::cout << "Тестирование на массиве длиной 10^5:" << std::endl;
//    std::vector<std::string> box_plot_files_10e5;
//    for (int i = 0; i < 50; i++) {
//        box_plot_files_10e5.push_back("file_boxplot_10e5/file_" + std::to_string(i) + ".txt");
//    }
//
//    // Векторы для хранения времени выполнения сортировок
//    std::vector<double> timeCocktail_10e5;
//    std::vector<double> timeHeap_10e5;
//    std::vector<double> timePigeonhole_10e5;
//
//    // Запускаем тесты
//    Test_time(box_plot_files_10e5, timeCocktail_10e5, timeHeap_10e5, timePigeonhole_10e5);
//
//    // Записываем времена в файл
//    writeTimesToFile("times_10e5.txt", timeCocktail_10e5);
//    writeTimesToFile("times_10e5_heap.txt", timeHeap_10e5);
//    writeTimesToFile("times_10e5_pigeonhole.txt", timePigeonhole_10e5);
//
//    return 0;
//}

//// Функция для чтения данных из файла
//std::vector<int> readFile(const std::string& filename) {
//    std::ifstream file(filename);
//    std::vector<int> data;
//    int value;
//
//    // Проверяем, открылся ли файл
//    if (!file.is_open()) {
//        std::cerr << "Ошибка при открытии файла: " << filename << std::endl;
//        return data; // Возвращаем пустой вектор в случае ошибки
//    }
//
//    // Чтение значений из файла
//    while (file >> value) {
//        data.push_back(value);
//    }
//
//    file.close(); // Закрываем файл
//    return data; // Возвращаем вектор данных
//}
//
//// Функция для записи результатов в файл
//void writeResultsToFile(const std::string& filename, const std::vector<std::string>& results) {
//    std::ofstream outFile(filename);
//    if (!outFile.is_open()) {
//        std::cerr << "Ошибка при открытии файла для записи: " << filename << std::endl;
//        return;
//    }
//
//    // Запись результатов в файл
//    for (const auto& result : results) {
//        outFile << result << std::endl; // Каждое значение на новой строке
//    }
//
//    outFile.close(); // Закрываем файл
//}
//
//// Тестирование времени для всех трех сортировок
//void Test_time(const std::vector<std::string>& filenames,
//    std::vector<std::string>& resultsCocktail,
//    std::vector<std::string>& resultsHeap,
//    std::vector<std::string>& resultsPigeonhole) {
//    for (const std::string& filename : filenames) {
//        // Читаем данные из файла
//        std::vector<int> data = readFile(filename);
//
//        if (data.empty()) continue; // Пропустить пустой вектор
//
//        // Измеряем время сортировки коктейльным встряхиванием
//        auto start = std::chrono::high_resolution_clock::now();
//        cocktailShakerSort(data);
//        auto end = std::chrono::high_resolution_clock::now();
//        std::chrono::duration<double> elapsed = end - start;
//        resultsCocktail.push_back(std::to_string(data.size()) + " - " + std::to_string(elapsed.count()));
//
//        // Читаем данные снова для следующей сортировки
//        data = readFile(filename);
//
//        // Измеряем время сортировки кучей
//        start = std::chrono::high_resolution_clock::now();
//        heapSort(data);
//        end = std::chrono::high_resolution_clock::now();
//        elapsed = end - start;
//        resultsHeap.push_back(std::to_string(data.size()) + " - " + std::to_string(elapsed.count()));
//
//        // Читаем данные снова для следующей сортировки
//        data = readFile(filename);
//
//        // Измеряем время сортировки по карманам
//        start = std::chrono::high_resolution_clock::now();
//        pigeonholeSort(data);
//        end = std::chrono::high_resolution_clock::now();
//        elapsed = end - start;
//        resultsPigeonhole.push_back(std::to_string(data.size()) + " - " + std::to_string(elapsed.count()));
//    }
//}
//
//int main() {
//    setlocale(LC_ALL, "Ru");
//
//    // Файлы для тестирования на массиве длиной 10^4
//    std::cout << "Тестирование на массиве длиной 10^4:" << std::endl;
//    std::vector<std::string> box_plot_files_10e4;
//    for (int i = 0; i < 50; i++) {
//        box_plot_files_10e4.push_back("test_input_1000_to_10000/file_" + std::to_string(i) + ".txt");
//    }
//
//    // Векторы для хранения результатов
//    std::vector<std::string> resultsCocktail_10e4;
//    std::vector<std::string> resultsHeap_10e4;
//    std::vector<std::string> resultsPigeonhole_10e4;
//
//    // Запускаем тесты
//    Test_time(box_plot_files_10e4, resultsCocktail_10e4, resultsHeap_10e4, resultsPigeonhole_10e4);
//
//    // Записываем результаты в файлы
//    writeResultsToFile("results_cocktail_10e4.txt", resultsCocktail_10e4);
//    writeResultsToFile("results_heap_10e4.txt", resultsHeap_10e4);
//    writeResultsToFile("results_pigeonhole_10e4.txt", resultsPigeonhole_10e4);
//
//    // Файлы для тестирования на массиве длиной 10^5
//    std::cout << "Тестирование на массиве длиной 10^5:" << std::endl;
//    std::vector<std::string> box_plot_files_10e5;
//    for (int i = 0; i < 50; i++) {
//        box_plot_files_10e5.push_back("test_input_1e5/file_" + std::to_string(i) + ".txt");
//    }
//
//    // Векторы для хранения результатов
//    std::vector<std::string> resultsCocktail_10e5;
//    std::vector<std::string> resultsHeap_10e5;
//    std::vector<std::string> resultsPigeonhole_10e5;
//
//    // Запускаем тесты
//    Test_time(box_plot_files_10e5, resultsCocktail_10e5, resultsHeap_10e5, resultsPigeonhole_10e5);
//
//    // Записываем результаты в файлы
//    writeResultsToFile("results_cocktail_10e5.txt", resultsCocktail_10e5);
//    writeResultsToFile("results_heap_10e5.txt", resultsHeap_10e5);
//    writeResultsToFile("results_pigeonhole_10e5.txt", resultsPigeonhole_10e5);
//
//    return 0;
//}

int main() {

    std::cout << "Тестирование сортировки коктейльным встряхиванием:" << std::endl;
    runTests(cocktailShakerSort);

    std::cout << "\nТестирование сортировки кучей (Heap Sort):" << std::endl;
    runTests(heapSort);

    std::cout << "\nТестирование сортировки по карманам (Pigeonhole Sort):" << std::endl;
    runTests(pigeonholeSort);

    return 0;
}