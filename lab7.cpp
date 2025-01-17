#include <vector>

class Solution {
public:
    int candy(std::vector<int>& ratings) {
        int n = ratings.size();
        std::vector<int> arr(n, 1);

        for (int i = 1; i < n; ++i) {
            if (ratings[i - 1] < ratings[i]) {
                arr[i] = arr[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; --i) {
            if (ratings[i] > ratings[i + 1]) {
                arr[i] = std::max(arr[i], arr[i + 1] + 1);
            }
        }

        int sum = 0;
        for (int i = 0; i < n; ++i) {
            sum += arr[i];
        }

        return sum;
    }
};
