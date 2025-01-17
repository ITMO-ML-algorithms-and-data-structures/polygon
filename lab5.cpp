#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <cmath>
#include <numeric>
#include <chrono>  // Для замера времени
#include <fstream>

// exchange sort

void exchangeSort(std::vector <int>& digits, const int& size) {
	for (int i = 0; i < size - 1; i++) {
		for (int j = i + 1; j < size; j++) {
			if (digits[i] > digits[j]) {
                std::swap(digits[i], digits[j]);
			}
		}
	}
}


// introsort

void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// сортировка вставками для небольших массивов
void insertionSort(std::vector<int>& arr, int left, int right) {
    for (int i = left + 1; i <= right; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= left && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

// вспомогательная функция для быстрой сортировки
int partition(std::vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

// выбор метода решения
void introsortUtil(std::vector<int>& arr, int begin, int end, int depthLimit) {
    if (end - begin < 16) { 
        insertionSort(arr, begin, end);
        return;
    }

    if (depthLimit == 0) {
        std::make_heap(arr.begin() + begin, arr.begin() + end + 1);
        std::sort_heap(arr.begin() + begin, arr.begin() + end + 1);
        return;
    }

    int pivot = partition(arr, begin, end);
    introsortUtil(arr, begin, pivot - 1, depthLimit - 1);
    introsortUtil(arr, pivot + 1, end, depthLimit - 1);
}

// функция для главной сортировки
void introsort(std::vector<int>& arr) {
    int n = arr.size();
    int depthLimit = 2 * log(n);
    introsortUtil(arr, 0, n - 1, depthLimit);
}

// вспомогательная функция для вывода массива
void printArray(const std::vector<int>& arr) {
    for (int num : arr) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
}

// функция для создания и перемешивания массива уникальных чисел
std::vector<int> all_unsorted(int size) {
    std::vector<int> arr(size);
    for (int i = 0; i < size; ++i) {
        arr[i] = i + 1;
    }

    std::random_shuffle(arr.begin(), arr.end());

    return arr;
}


// pigeonhole sort

void pigeonholeSort(std::vector<int>& arr) {

    int min = arr[0], max = arr[0];
    for (int num : arr) {
        if (num < min) min = num;
        if (num > max) max = num;
    }
    int range = max - min + 1;

    // каждый вектор представляет норку, содержащую элементы
    std::vector<std::vector<int>> holes(range);

    for (int num : arr) {
        holes[num - min].push_back(num);
    }

    int index = 0;
    for (const auto& hole : holes) {
        for (int num : hole) {
            arr[index++] = num;
        }
    }
}


bool is_sorted(const std::vector <int>& digits, const int& size) {
    bool flag = true;
    for (int i = 0; i < size - 1; i++) {
        if (digits[i] > digits[i + 1]) {
            flag = false;
        }
    }
    return flag;
}

std::vector <int> random_digits(const int& size) { // заполнение случайными числами
    std::vector<int> random_digits(size);
    srand(time(0));
    std::generate(random_digits.begin(), random_digits.end(), std::rand);
    return random_digits;
}

std::vector <int> all_sorted() { // отсортированные числа
    std::vector<int> vec;
    for (int i = 0; i < 1000; i++) {
        vec.push_back(i);
    }
    return vec;
}

std::vector <int> all_unsorted() { // неотсортированные числа
    std::vector<int> vec;
    for (int i = 1000; i > 0; i--) {
        vec.push_back(i);
    }
    return vec;
}

int test_passed = 0; // пройденные тесты
int test_failed = 0; // нейпройденные тесты

void assertEqual(const std::vector <int>& digits, const int& size, const std::string& testName) {
    if (is_sorted(digits, size)) {
        std::cout << "[PASSED] " << testName << "\n";
        test_passed++;
    }
    else {
        std::cout << "[NOT PASSED] " << testName << "\n";
        test_failed++;
    }
}

void report() { // Отчёт по тестам
    std::cout << "\ntotal tests passed: " << test_passed << "\n";
    std::cout << "total tests not passed: " << test_failed << "\n";
}

void exchangesort_test() {
    // лучший случай (все элементы отсортированы)
    std::vector <int> best = all_sorted();
    exchangeSort(best, 1000);
    assertEqual(best, 1000, "test: exchange sort best case");
    // обычный случай (все элементы отсортированы)
    std::vector <int> average = random_digits(1000);
    exchangeSort(average, 1000);
    assertEqual(average, 1000, "test: exchange sort average case");
    // худший случай (все элементы отсортированы)
    std::vector <int> worst = all_unsorted();
    exchangeSort(worst, 1000);
    assertEqual(worst, 1000, "test: exchange sort worst case");
}


void introsort_test() {
    // лучший случай (все элементы одинаковые)
    std::vector<int> best(1000, 0);
    introsort(best);
    assertEqual(best, 1000, "test: introsort best case");

    // обычный случай (часть элементов различна)
    std::vector<int> average = random_digits(1000);
    introsort(average);
    assertEqual(average, 1000, "test: introsort average case");

    // худший случай (все элементы разные)
    std::vector<int> worst = all_unsorted();
    introsort(worst);
    assertEqual(worst, 1000, "test: introsort worst case");
}

void pigeonhole_test() {
    // лучший случай (все элементы одинаковые)
    std::vector<int> best(1000, 0);
    pigeonholeSort(best);
    assertEqual(best, 1000, "test: pigeonhole sort best case");

    // обычный случай (часть элементов различна)
    std::vector<int> average = random_digits(1000);
    pigeonholeSort(average);
    assertEqual(average, 1000, "test: pigeonhole sort average case");

    // худший случай (все элементы разные)
    std::vector<int> worst = all_unsorted();
    pigeonholeSort(worst);
    assertEqual(worst, 1000, "test: pigeonhole sort worst case");
}

// Функция для замера времени выполнения сортировки
double measureTime(void (*sortFunc)(std::vector<int>&), std::vector<int>& arr) {
    auto start = std::chrono::high_resolution_clock::now();
    sortFunc(arr);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    return duration.count();  // Время в секундах
}

// // Функция для записи результатов в CSV файл
// void saveResultsToFile() {
//     std::ofstream file("results.csv");
//     if (file.is_open()) {
//         file << "size, exchangeSort_time, introsort_time, pigeonholeSort_time\n";  // Заголовок файла
//         std::vector<int> arr_sizes = {100, 200, 300, 400, 500, 1000, 2000};  // Размеры массивов
//         for (int size : arr_sizes) {
//             std::vector<int> arr = random_digits(size);  // Генерируем случайный массив
            
//             double exchangeSort_time = measureTime(exchangeSort, arr);
//             double introsort_time = measureTime(introsort, arr);
//             double pigeonholeSort_time = measureTime(pigeonholeSort, arr);
            
//             file << size << "," << exchangeSort_time << "," << introsort_time << "," << pigeonholeSort_time << "\n";  // Запись данных
//         }
//         file.close();
//     }
// }



void run_tests() { // запуск тестов
    exchangesort_test();
    introsort_test();
    pigeonhole_test();
    report();
    // saveResultsToFile();  // Сохраняем результаты
    // std::cout << "Results saved to results.csv\n";
}

int main() {
    run_tests();
    return 0;
}
