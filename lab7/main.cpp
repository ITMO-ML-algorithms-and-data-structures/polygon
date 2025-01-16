#include <vector>
#include <iostream>
#include <algorithm>

using namespace std;

#define ll long long

ll calculate(ll x, ll y, ll n, ll m, ll k) {
    ll width = min(min(x + 1, m - x), min(k, m - k + 1));
    ll height = min(min(y + 1, n - y), min(k, n - k + 1));
    return width * height;
}

void solve() {
    ll n, m, k, w;
    cin >> n >> m >> k >> w;
    vector<ll> gorillas(w);
    for (int i = 0; i < w; i++) cin >> gorillas[i];

    vector<ll> coefficients_array(0);
    for (ll y = 0; y < n; y++) {
        for (ll x = 0; x < m; x++) {
            coefficients_array.push_back(calculate(x, y, n, m, k));
        }
    }
    sort(coefficients_array.begin(), coefficients_array.end());
    reverse(coefficients_array.begin(), coefficients_array.end());
    sort(gorillas.begin(), gorillas.end());
    reverse(gorillas.begin(), gorillas.end());

    ll answer = 0;
    for (int i = 0; i < w; i++) {
        answer += gorillas[i] * coefficients_array[i];
    }

    cout << answer << '\n';
}



int main() {
    int t;
    cin >> t;
    while (t--) solve();
}