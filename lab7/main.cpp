#include <bits/stdc++.h>
using namespace std;

const int mod = 998244555;

int main() {
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vector<int> v(n);
        int one = 0;
        for(int i; i < n; i++){
            cin >> v[i];
            if (v[i] == 1){
                one++;
            }
        }
        sort(v.begin(), v.end(), greater<int>());
        int j = n - 1;
        long long ans = 1;
        while(j >= 0){
            if(v[j] % 2 == 0 && one > 1){
                v[j]++;
                one--;
            }
            ans = (ans * v[j]) % mod;
            j--;
        }
        cout << ans << '\n';
    }
    return 0;
}
