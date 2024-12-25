#include <vector>

class Solution {
public:
    int minSwap(std::vector<int>& a, std::vector<int>& b) {
        const int INF = 1000 * 1000 * 1000;
        int minSwapsLastSwapped = 1;
        int minSwapsLastNot = 0;
        for (int i = 1; i < (int)a.size(); i++) {
            int nextMinSwapsLastSwapped = INF;
            // i - swapped, i-1 - swapped
            if (a[i] > a[i-1] && b[i] > b[i-1]) {
                nextMinSwapsLastSwapped = std::min(nextMinSwapsLastSwapped, minSwapsLastSwapped + 1);
            }
            // i - swapped, i-1 - not swapped
            if (a[i] > b[i-1] && b[i] > a[i-1]) {
                nextMinSwapsLastSwapped = std::min(nextMinSwapsLastSwapped, minSwapsLastNot + 1);
            }

            int nextMinSwapsLastNot = INF;
            // i - not swapped, i-1 - not swapped
            if (a[i] > a[i-1] && b[i] > b[i-1]) {
                nextMinSwapsLastNot = std::min(nextMinSwapsLastNot, minSwapsLastNot);
            }
            // i - not swapped, i-1 - swapped
            if (a[i] > b[i-1] && b[i] > a[i-1]) {
                nextMinSwapsLastNot = std::min(nextMinSwapsLastNot, minSwapsLastSwapped); 
            }
            minSwapsLastSwapped = nextMinSwapsLastSwapped;
            minSwapsLastNot = nextMinSwapsLastNot;
        }
        return std::min(minSwapsLastSwapped, minSwapsLastNot);
    }
};
