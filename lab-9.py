import numpy as np

def f(arr):
    arr = np.array(arr)
    unique, counts = np.unique(arr, return_counts=True)  # Находим уникальные элементы и их количество
    chet_elements = unique[counts % 2 == 0] # Берем только элементы, которые встречаются четное число раз
    result = arr[np.isin(arr, chet_elements)] # Сохраняем только те элементы, которые встречаются четное число раз
    return result

# Пример
a = [1, 1, 2, 3, 3, 3]
print(f(a))