import numpy as np # импортируем numpy
array = list(map(int, input().split())) # вводим массив
np_array = np.array(array) # переводим массив в numpy массив
count = np.sum(np_array % 3 == 0) # cуммируем по всем элементам, делящимся на 3
print(count)