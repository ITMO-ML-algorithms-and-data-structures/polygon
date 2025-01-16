#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;


vector<int> shuffle(vector<int> array, long double p) {
    // array - массив целых чисел
    // p - вероятность поменять местами пару элементов
    vector<int> array_copy(array);
    int n = (int)array.size();
    long double ld_n = (long double)array.size();

    srand(time(0));
    for (int i = 0; i < n; i++) {
        long double probability = static_cast<long double>(rand()) / (static_cast<long double>(RAND_MAX));
        long double index_k = static_cast<long double>(rand()) / (static_cast<long double>(RAND_MAX));
        int index = (int)(ld_n * index_k);
        if (probability < p) swap(array_copy[i], array_copy[index]);
    }

    return array_copy;
}


int main() {
    int n;
    cin >> n;
    vector<int> example(n);
    for (int i = 0; i < n; i++) cin >> example[i];

    cout << "Случайно перемешанный массив:" << '\n';
    auto shuffled_example = shuffle(example, 1.0);
    for (auto i : shuffled_example) cout << i << ' ';
}
