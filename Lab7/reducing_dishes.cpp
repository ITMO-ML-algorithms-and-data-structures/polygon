#include <vector>
#include <algorithm>

class Solution {
public:

    int maxSatisfaction(std::vector<int>& satisfaction) {
        
        std::sort(satisfaction.rbegin(), satisfaction.rend()); // Сортируем массив в порядке невозрастания

        if (satisfaction[0] <= 0) return 0; // Если самое большое удовлетворение <= 0, то положительный ответ никак не получится получить

        int cur_satisfactions_sum = satisfaction[0];
        int coeff = satisfaction[0];

        for (int i = 1; i < satisfaction.size(); i++) {

            if (coeff + cur_satisfactions_sum + satisfaction[i] > coeff) {
                coeff = coeff + cur_satisfactions_sum + satisfaction[i];
                cur_satisfactions_sum += satisfaction[i];
            }
            else break;

        }

        return coeff;

    }

};