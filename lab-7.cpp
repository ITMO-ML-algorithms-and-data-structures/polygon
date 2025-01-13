#include <iostream>
#include <vector>
#include <algorithm>

int maxSatisfaction(std::vector<int> satisfaction) {
    sort(satisfaction.begin(), satisfaction.end());
    int result = 0, total = 0, n = satisfaction.size(); // 12 байт
    for (int i = n - 1; i >= 0 && satisfaction[i] > -total; --i) { // 4 байта
        total += satisfaction[i];
        result += total;
    }
    return result;
}

int main()
{
    std::vector<int> test_array = { -1, -8, 0, 5, -7 };
    std::cout << maxSatisfaction(test_array);

}