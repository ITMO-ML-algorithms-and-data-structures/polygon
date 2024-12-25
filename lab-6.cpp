#include <iostream>
#include <vector>

int reverse(int x) {
    int result = 0;
    while (x != 0) { // O(x_str.size())
        int digit = x % 10; // 4 байта 
        if ((result > INT_MAX / 10) or (result < INT_MIN / 10)) { // O(1)
            return 0;
        }
        result = result * 10 + digit; // O(1)
        x = x / 10; // O(1)
    }
    return result;
} // O(кол-во цифр в x)

double myPow(double x, int n) {
    double result = 1;
    if (n == 0) {
        return 1;
    }
    else if (n < 0) {
        x = 1 / x;
        n = abs(n);
    }

    for (int i = 0; i < n; ++i) { // O(n), 4 байт
        result *= x; // O(1)
    }

    return result;
}

int main() {

    int input;
    std::cout << "Enter the number that you want to reverse: ";
    std::cin >> input;

    std::cout << reverse(input) << std::endl;

    double number;
    std::cout << "Enter the number that you want to degree: ";
    std::cin >> number;

    int degree;
    std::cout << "Enter the degree: ";
    std::cin >> degree;

    std::cout << myPow(number, degree) << std::endl;

    return 0;
}