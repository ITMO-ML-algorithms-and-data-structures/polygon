
#include <mlpack.hpp>
#include <mlpack/methods/linear_regression/linear_regression.hpp>
#include <armadillo>

#include <iostream>
#include <vector>

#include "lab4_extra/modelling.cpp"
#include "lab4_extra/reading.cpp"
#include "lab4_extra/utils.cpp"


// идея такая - возьмем те, что коррелируют с таргетом больше чем на |mincorr|
std::vector<int> correlation_fiter(const arma::mat &dataset, int target, double mincorr) {
    arma::mat correlation = arma::cor(dataset);
    std::vector<int> features;

    for (size_t i = 0; i < dataset.n_cols; ++i) {
        if (i != target && std::abs(correlation(target, i)) >= mincorr) {
            features.push_back(i);
        }
    }

    return features;
}

// оставляем в дс только те фичи, что нам нужны
arma::mat select(const arma::mat &dataset, const std::vector<int> &features) {
    arma::uvec indices(features.size());
    for (size_t i = 0; i < features.size(); ++i) {
        indices(i) = features[i];
    }
    return dataset.cols(indices);
}

// 
/**
 * получаем все возможные комбинации фичей.
 * главное, что нужно реализовать в этой лабе.
 *
 * @param dataset - датасет
 * @param target - индекс таргета
 */
std::vector<std::vector<int>> get_features(const arma::mat &dataset, int target) {
    std::vector<std::vector<int>> features;

    std::vector<int> filtered_features = correlation_fiter(dataset, target, 0.2);
    int num_features = filtered_features.size();

    for (int mask = 1; mask < (1 << num_features); ++mask) {
        std::vector<int> features2drop;

        for (int j = 0; j < num_features; ++j) {
            if (mask & (1 << j)) {
                features2drop.push_back(filtered_features[j]);
            }
        }

        if (features2drop.size() < 2) {
            continue;
        }

        features.push_back(features2drop);
    }

    return features;
}