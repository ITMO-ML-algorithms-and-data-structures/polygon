#include <vector>
#include <iostream>

using namespace std;

int MOD = 998244353;

int sum(int a, int b) {
    int s = a + b;
    if (s < MOD) return s;
    return s - MOD;
}

int main() {
    int n;
    cin >> n;

    // Решето Эратосфена
    vector<int> divisors_count(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        for (int j = 2 * i; j <= n; j += i) divisors_count[j]++;
    }

    vector<int> dp(n + 1, 1);
    int s = 1;
    for (int i = 2; i <= n; i++) {
        dp[i] = sum(s, divisors_count[i]);
        s = sum(s, dp[i]);
    }
    cout << dp[n];
}