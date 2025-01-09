#импортируем библиотеку
import numpy as np
#создаем функцию
def find_sum(array):
    #берем уникальные элементы и их кол-во
    uniq, count = np.unique(array, return_counts=True)
    #фильтруем уникальные элементы по их кол-ву
    ans = sum(uniq[count >= 2])
    #возвращаем ответ
    return ans