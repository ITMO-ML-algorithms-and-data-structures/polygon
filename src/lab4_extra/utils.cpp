#include <iostream>
#include <string>

#include <vector>

#define LOG(X) std::cout << X << "\n";

/**
 * @brief Вывод результатов
 * @warning Не изменяйте эту функцию.
 */
void print_results(float &baseline_score,
    float &best_score,
    int &total_checked,
    std::vector<int> &best_features) {

    LOG("baseline \t>" << baseline_score);
    LOG("best \t\t>" << best_score);
    LOG("total checked \t>" << total_checked);

    std::cout << "selected features idxs >";
    for (int idx : best_features) {
        std::cout << idx << " ";
    }
    std::cout << std::endl;
}

bool check_results(float& baseline_score, float& best_score) {
    if (best_score > baseline_score) {
        return true;
    } else {
        return false;
    }
}