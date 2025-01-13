import numpy as np

# Функция, которая возвращает количество элементов в массиве, которые больше среднего арифметического
def count_more_than_mean(array):

    mean_value = np.mean(array)

    count = np.sum(array > mean_value)

    return count

array = [1, 1, 2, 3, 1, 5]

print(count_more_than_mean(array))