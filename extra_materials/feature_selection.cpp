/*
Как установить mlpack читать тут: https://www.mlpack.org/doc/quickstart/cpp.html

Компиляция программы на mac m1:
g++-14 -O3 -std=c++17 -I/opt/homebrew/include -L/opt/homebrew/lib feature_selection.cpp -o ./main -larmadillo -fopenmp
*/

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

// библиотеки которые необходи установить. Читать тут: https://www.mlpack.org/download.html
#define MLPACK_PRINT_INFO
#define MLPACK_PRINT_WARN
#include <mlpack.hpp>
#include <mlpack/methods/linear_regression/linear_regression.hpp>

// Файл в этой же папке, который я написал для задачи. Пока он обучает модель (черный ящик)
// и возвращает метрику качества (RMSE по умолчанию)
#include "modelling.cpp"


class Dynamic_bitset{
    public:
        std::vector<bool> mask;

    Dynamic_bitset(){}
    //Перевод int в битмаску
    Dynamic_bitset(int num, int size){
        if (num <= std::pow(2, size)-1){
            std::vector<bool> mask (size);
                for (int i = size-1; i>= 0; i--){
                    mask[i] = num % 2;
                    num /= 2;
                }
                this->mask = mask;
            }
        //Случай, когда число не помещается в битмаску    
            else{
                throw std::runtime_error("Incorrect mask dimension"); 
            }

        } 
};

int feature_selection()
{
    // path to *.csv file
    // Будьте осторожны с путем. Сейчас вы в папке, но файл находится на уровень выше
    const char* path = "../data/simulated_dataset.csv";

    // Код, которым можно считать набор данных, который дальше требуется анализировать
    arma::mat dataset;
    if (!mlpack::data::Load(path, dataset)) {
        // not fatal and not transpose (если false, false, mlpack::data::FileType::AutoDetect)
        throw std::runtime_error("Could not read *.csv!");
    }

    float score;
    float score_all_features = evaluate_dataset(dataset, dataset.n_rows - 1);
    const int mask_size = dataset.n_rows - 1;
    std::vector <int> idx_dr;
    short num_features = mask_size;
    float score_best_features = INFINITY;
    Dynamic_bitset best_mask;
    
    //Пербор всех возможных комбинаций фичей через битмаску
    for (int i = 1; i < std::pow(2, mask_size) - 1; i++) { 
        Dynamic_bitset bit_mask(i, mask_size);
        //Выбор фичей на удаление
        for (int j = 0; j < mask_size; j++){
            if (!bit_mask.mask[j]){
                idx_dr.push_back(j);
            }
        }

        arma::mat new_dataset = drop_columns(dataset, idx_dr);
        int n_rows =  new_dataset.n_rows;
        
        //Подсчёт RMSE послед удаление фичей
        score = evaluate_dataset(new_dataset, n_rows - 1);
        //Проверка, чтобы RMSE не ухудшилась больше чем на 10%
        if (((score - score_all_features) / score_all_features) <= 0.1){
            //Проверка количества выбранных фичей
            if (n_rows < num_features){
                score_best_features = score;
                num_features = n_rows;
                best_mask = bit_mask;
            }
            //Случай, когда количество фичей совпало с лучшем вариантом
            else if (n_rows == num_features){
                //Проверка, где лучше метрика
                if (score <= score_best_features){
                    score_best_features = score;
                    num_features = n_rows;
                    best_mask = bit_mask;
                }
            }
        }
    idx_dr.clear();
    }
    std::cout << "RMSE with all features: "<< score_all_features << "\n"
              << "RMSE with the best choice of features: " << score_best_features << '\n' 
              << "The number of selected features: " << num_features-1 << '\n'
              << "Bitmask of selected features: " ;
    for (int i = 0; i < best_mask.mask.size(); i++){std::cout << best_mask.mask[i] << ' ';}
    std::cout << '\n';
    return score;
}

int main() {
    feature_selection();
    return 0;
}
