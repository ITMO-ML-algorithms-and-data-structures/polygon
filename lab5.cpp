#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


void bubbleSort(vector<int>& arr) {
  int n = arr.size();
  for (int i = 0; i < n-1; i++) {
    for (int j = 0; j < n-i-1; j++) {
      if (arr[j] > arr[j+1]) {
        int curr = arr[j];
        arr[j] = arr[j+1];
        arr[j+1] = curr;
      }
    }
  }
}


// функции для quickSort
void swap(int &a, int &b) {
  int temp = a;
  a = b;
  b = temp;
}

int partition(vector<int>& arr, int low, int high) {
  int pivot = arr[high];
  int i = (low - 1);

  for (int j = low; j < high; j++) {
    if (arr[j] < pivot) {
      i++;
      swap(arr[i], arr[j]);
    }
  }
  swap(arr[i + 1], arr[high]);
  return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
  if (low < high) {
    int pi = partition(arr, low, high);

    quickSort(arr, low, pi - 1);
    quickSort(arr, pi + 1, high);
  }
}


// функции для radixSort

void countingSort(vector<int>& arr, int exp) {
  vector<int> count(10, 0);
  vector<int> output(arr.size());

  for (int num : arr) {
    count[(num / exp) % 10]++;
  }

  for (int i = 1; i < 10; i++) {
    count[i] += count[i - 1];
  }

  for (int i = arr.size() - 1; i >= 0; i--) {
    int digit = (arr[i] / exp) % 10;
    output[count[digit] - 1] = arr[i];
    count[digit]--;
  }

  arr = output;
}

void radixSort(vector<int>& arr) {
  int maxVal = *max_element(arr.begin(), arr.end());

  for (int exp = 1; maxVal / exp > 0; exp *= 10) {
    countingSort(arr, exp);
  }
}


// тесты
void quickSortForTest(vector<int>& arr) {
  quickSort(arr, 0, arr.size() - 1);
}
void testSortingAlgorithm(void (*sortFunc)(vector<int>&), const string& name) {
  // Лучший случай
  vector<int> bestCase = {1, 2, 3, 4, 5};
  sortFunc(bestCase);
  if (is_sorted(bestCase.begin(), bestCase.end())) {
    cout << name << " passed best case!" << endl;
  } else {
    cout << name << " failed best case!" << endl;
  }

  // Худший случай
  vector<int> worstCase = {5, 4, 3, 2, 1};
  sortFunc(worstCase);
  if (is_sorted(worstCase.begin(), worstCase.end())) {
    cout << name << " passed worst case!" << endl;
  } else {
    cout << name << " failed worst case!" << endl;
  }

  // Средний случай
  vector<int> averageCase = {3, 1, 4, 5, 2};
  sortFunc(averageCase);
  if (is_sorted(averageCase.begin(), averageCase.end())) {
    cout << name << " passed average case!" << endl;
  } else {
    cout << name << " failed average case!" << endl;
  }
}


// функция для вывода массива
void printArray(const vector<int>& arr) {
  for (int i = 0; i < arr.size(); i++) {
    cout << arr[i] << " ";
  }
  cout << endl;
}


int main() {
  /*
  vector<int> arr = {203, 108, 57, 99, 404, 567, 12, 230};
  int n = arr.size();

  cout << "Array before sorting: ";
  printArray(arr);
  bubbleSort(arr);
  quickSort(arr, 0, arr.size() - 1);
  radixSort(arr);
  cout << "Array after sorting: ";
  printArray(arr);
   */

  testSortingAlgorithm(bubbleSort, "Bubble Sort");
  testSortingAlgorithm(quickSortForTest, "Quick Sort");
  testSortingAlgorithm(radixSort, "Radix Sort");


  return 0;
}
