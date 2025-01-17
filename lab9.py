import numpy as np

def countAndReplace(arr):
    # максимальное значение в массиве для определения диапазона
    max_value = np.max(arr)
    
    # количество каждого элемента с помощью np.bincount
    counts = np.bincount(arr)
    
    # заменяем значения в массиве на количество их вхождений
    result = np.array([counts[val] for val in arr])
    
    return result

# пример
input_array = np.array([1, 2, 1, 5, 1, 2])
output_array = countAndReplace(input_array)

print("Входной массив:", input_array)
print("Выходной массив:", output_array)
