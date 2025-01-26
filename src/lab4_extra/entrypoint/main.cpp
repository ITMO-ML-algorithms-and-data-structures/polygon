#define ARMA_WARN_LEVEL 1

#include "../../config.cpp"
#include "../../feature_selection.cpp"

/**
 * запуск отбора фичей
 * @warning Не изменяйте эту функцию.
 */
int main() {
    arma::mat dataset = loadDataset(DATASET_PATH);

    int target_idx;
    if (DATASET_TARGET_IDX < 0) {
        target_idx = dataset.n_cols - 1;
    } else {
        target_idx = DATASET_TARGET_IDX;
    }

    float baseline_score = evaluate_dataset(dataset, target_idx);

    float best_score = 1;
    int counter = 0;
    std::vector<int> best_features;
    std::vector<std::vector<int>> features = get_features(dataset, target_idx);

    for (auto &features2drop : features) {

        if ((dataset.n_cols - features2drop.size() - 1) < 2) {
            throw std::runtime_error("Мало признаков для обучения.");
        }

        float score = evaluate_dataset(drop_columns(dataset, features2drop), target_idx);
        if ((score > 0) && (score <= (baseline_score * .9f)) && (score < best_score)) {
            best_score = score;
            best_features = features2drop;
        }
        counter++;
    }

    print_results(baseline_score, best_score, counter, best_features);
    
    return check_results(baseline_score, best_score);
}