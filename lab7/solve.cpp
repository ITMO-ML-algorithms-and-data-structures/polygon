#include <vector>
#include <algorithm>

class Solution {
public:
    int maxSatisfaction(std::vector<int>& satisfaction) {
        int n = satisfaction.size();
        std::sort(satisfaction.begin(), satisfaction.end());

        int running_sum = 0;
        int max_score = 0;
        for (int i = n - 1; i >= 0; i--) {
            int new_sum = running_sum + satisfaction[i];
            if (max_score + new_sum > max_score) {
                running_sum = new_sum;
                max_score += running_sum;
            } else {
                break;
            }
        }

        return max_score;
    }
};