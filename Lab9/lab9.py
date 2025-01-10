import numpy as np

def find_longest_sequence(array: list) -> int:
    """
    Поиск самой длинной последовательности одинаковых элементов в массиве

    Parameters
    ----------
    array : list
        Массив для поиска.
    
    Returns
    ----------
    out : int
        Длина самой длинной последовтельности одинаковых элементов в массиве.
    """

    boundaries = np.diff(array) != 0 # Находим границы изменений элементов
    boundaries = np.concatenate(([True], boundaries, [True])) # Добавляем границы в начало и конец для корректности

    indices = np.where(boundaries)[0] # Находимы индексы, где происходит смена элементов

    lengths = np.diff(indices) # Находим длины последовательностей одинаковых элементов

    return np.max(lengths) # Возвращаем максимальную длину
