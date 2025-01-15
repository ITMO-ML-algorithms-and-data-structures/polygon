import numpy as np

def max_index (arr, n):
    arr = np.asarray(arr)
    # 1. массив пуст (нет максимального элемента)
    if arr.size == 0:
        return -1

    # 2. находим максимальное значение
    max_value = np.max(arr)

    # 3. находим все индексы максимальных элементов массива
    # создаем массив булевых значений, затем получаем индексы (значений True), поскольку массив одномерный то берем первый элемент кортежа
    max_indices = np.where(arr == max_value)[0]

    # 4. если n больше чем количество max_value, возвращаем -1
    if n > max_indices.size:
        return -1

    # 4. Возвращаем (n-1)-й элемент
    return max_indices[n - 1]


# Пример использования
if __name__ == "__main__":
    arr = np.array([3, 2, 3, 3, 1])
    n = 2
    result = max_index(arr, n)
    print(result)  # ожидаем 2