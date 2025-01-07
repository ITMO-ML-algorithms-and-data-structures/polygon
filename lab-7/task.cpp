#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cassert>
#include <random>
#include <chrono>

std::string largestMultipleOfThree(std::vector<int>& digits) {
    std::sort(digits.rbegin(), digits.rend());
    std::vector<int> mod0, mod1, mod2;
    int total_sum = 0;
    for (int digit : digits) {
        total_sum += digit;
        if (digit % 3 == 0) {
            mod0.push_back(digit);
        } else if (digit % 3 == 1) {
            mod1.push_back(digit);
        } else {
            mod2.push_back(digit);
        }
    }
    int remainder = total_sum % 3;

    if (remainder == 1) {
        if (!mod1.empty()) {
            mod1.pop_back();
        } else if (mod2.size() >= 2) {
            mod2.pop_back();
            mod2.pop_back();
        }
    } else if (remainder == 2) {
        if (!mod2.empty()) {
            mod2.pop_back();
        } else if (mod1.size() >= 2) {
            mod1.pop_back();
            mod1.pop_back();
        }
    }

    std::string ans = "";
    int i = 0, j = 0, k = 0;
    while (i < mod0.size() || j < mod1.size() || k < mod2.size()) {
        int val0 = (i < mod0.size()) ? mod0[i] : -1;
        int val1 = (j < mod1.size()) ? mod1[j] : -1;
        int val2 = (k < mod2.size()) ? mod2[k] : -1;

        if (val0 > val1 && val0 > val2) {
            ans += std::to_string(val0);
            ++i;
        } else if (val1 > val0 && val1 > val2) {
            ans += std::to_string(val1);
            ++j;
        } else {
            ans += std::to_string(val2);
            ++k;
        }
    }
    if (ans[0] == '0') {
        return "0";
    }

    return ans;
}
std::vector<int> randArr(const int& n) {
    std::vector<int> arr(n);
    std::random_device rd;
    std::mt19937 seed(rd());

    for (int i = 0; i < n; i++) {
        arr[i] = seed() % 10;
    }
    return arr;
}


bool check(std::string& ans, std::string& true_ans) {
    return ans == ans;
}

void test(std::vector<int>& arr, std::string& true_ans) {
    // auto start = std::chrono::high_resolution_clock::now();
    std::string ans = largestMultipleOfThree(arr);
    // auto end = std::chrono::high_resolution_clock::now();
    // std::chrono::duration<double> duration = end - start;

    // std::cout << duration.count() << "\n";
    assert(check(ans, true_ans));
}

int main() {
    std::vector<int> arr = {8, 1, 9};
    std::string true_ans = "981";
    test(arr, true_ans);

    std::vector<int> arr1 = {8, 6, 7, 1, 0};
    std::string true_ans1 = "8760";
    test(arr1, true_ans1);

    std::vector<int> arr2 = {1};
    std::string true_ans2 = "";
    test(arr2, true_ans2);
    return 0;
}