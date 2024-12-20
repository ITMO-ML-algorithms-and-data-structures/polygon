#include <vector>
#include <algorithm>

class Solution {
public:

    int maxSatisfaction(std::vector<int>& satisfaction) {
        
        std::sort(satisfaction.rbegin(), satisfaction.rend()); // Сортируем массив в порядке невозрастания

        if (satisfaction[0] <= 0) return 0; // Если самое большое удовлетворение <= 0, то положительный ответ никак не получится получить

        int cur_satisfactions_sum = satisfaction[0]; // Переменная для хранения суммы удовлетворений приготовленных блюд
        int coeff = satisfaction[0]; // Переменная для хранения наибольшего коэффициента 

        for (int i = 1; i < satisfaction.size(); i++) {

            int new_coeff = coeff + cur_satisfactions_sum + satisfaction[i]; // Считаем новый коэффициент

            if (new_coeff > coeff) { // Если он больше наибольшего, то меняем наибольший на него и добавляем в переменную cur_satisfactions_sum текущее блюдо
                coeff = new_coeff;
                cur_satisfactions_sum += satisfaction[i];
            }
            else break; // Иначе заканчиваем (т.к. массив отсортирован в порядке невозрастания, то больше коэффициент сделать уже не получится)

        }

        return coeff;

    }

};