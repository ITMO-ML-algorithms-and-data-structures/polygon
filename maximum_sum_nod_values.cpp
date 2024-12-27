#include <vector>
#include <iostream>

using std::vector, std::min;

long long maximum_value_sum(vector<int>& nums, int k, vector<vector<int>>& edges) { //24+4*n (nums) + 4 (k) + 24+24*m+4*l (edges)
        int n = nums.size(); //4 байт
        long long ans = 0; //8 байт
        int xor_d = 1e9; //4 байт
        int nxor_d = 1e9; //4 байт
        int cnt = 0; //4 байт
        for (int i = 0 ; i < n ; i++) {
            int xor_val = nums[i]^k; //4 байт
            if (xor_val > nums[i]) {
                cnt++;
                ans += xor_val; 
                xor_d = min(xor_d , xor_val - nums[i]);
            } else {
                ans += nums[i];
                nxor_d = min(nxor_d , nums[i]-xor_val); 
            }
        } //всего один цикл, проходящий по всем вершинам, поэтому O(N)
        if (cnt%2 == 0) 
            return ans;

        return ans - min(xor_d, nxor_d);
    }

int main() {
    vector<int> nums = {24,78,1,97,44};
    vector<vector<int>> edges = {{0,2}, {1,2}, {4,2}, {3,4}};
    int k = 6;

    std::cout << maximum_value_sum(nums, k, edges);
    }
