import numpy as np


def longest_even_sequence(arr):
    # Создаем маску, которая будет отражать четные числа
    is_even = arr % 2 == 0

    '''
    Вычислим разность между соседними элементами в маске. 
    Добавляем в начало и в конец по 0 для того, чтобы учесть
    послед-ть в начале массива или в конце.
    (с индексацией 1 в diff указывает на начало послед-ти, -1 - на конец)
    К примеру: [1,2,2] -is_even> [0,1,1] -diff> [0,1,0,-1]
    '''
    diff = np.diff(is_even, prepend=0, append=0)

    # Находим индексы начал и концов четных послед-тей
    # where возвращает tuple, поэтому берем [0]
    starts = np.where(diff == 1)[0]
    ends = np.where(diff == -1)[0]

    '''
    Вычитаем  "концы" послед-тей из "начал", чтобы получить длины.
    (prepend и append в diff обеспечили нам равное 
    кол-во элементов в массивах starts и ends)
    Вернемся к примеру: starts = [1], ends = [3], lengths = [2]
    '''
    lengths = ends - starts

    return lengths.max() if lengths.size > 0 else 0


def main():
    arr = np.array([1, 2, 4, 6, 1, 8, 10, 1, 2, 4, 1])
    assert (longest_even_sequence(arr) == 3)
    assert (longest_even_sequence(np.array([])) == 0)
    assert (longest_even_sequence(np.array([1, 3])) == 0)
    assert (longest_even_sequence(np.array([2, 4, 6])) == 3)


if __name__ == "__main__":
    main()
