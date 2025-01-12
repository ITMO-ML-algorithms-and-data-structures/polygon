import numpy as np
import time
import os

def clear_console():
    """Очистка консоли для обновления экрана"""
    os.system('clear')

def initialize_random_grid(rows, cols):
    """Инициализация игрового поля случайными живыми клетками"""
    return np.random.choice([0, 1], size=(rows, cols), p=[0.6, 0.4])

def update_grid(grid):
    """Обновление игрового поля"""
    rows, cols = grid.shape

    # Новое поле
    new_grid = np.zeros((rows, cols), dtype=int)

    for row in range(rows):
        for col in range(cols):
            # Сушествующие соседи клетки
            neighbors = (
                grid[row-1, col-1] + grid[row-1, col] + grid[row-1, (col+1) % cols] +
                grid[row, col-1] + grid[row, (col+1) % cols] +
                grid[(row+1) % rows, col-1] + grid[(row+1) % rows, col] + grid[(row+1) % rows, (col+1) % cols]
            )

            # Правила игры
            if grid[row, col] == 1:
                new_grid[row, col] = 1 if neighbors in [2, 3] else 0
            else:
                new_grid[row, col] = 1 if neighbors == 3 else 0

    return new_grid

def display_grid(grid):
    """Вывод поля в консоль"""
    for row in grid:
        print(''.join(['█' if cell else ' ' for cell in row]))

def game_of_life(rows=20, cols=40, generations=100, delay=0.2):
    """Функция запускающая игру"""
    # Игровое поле
    grid = initialize_random_grid(rows, cols)

    # Запуск игры
    for generation in range(generations):
        clear_console() # Очистка консоли
        print(f"Поколение: {generation + 1}") # Номер поколения
        display_grid(grid) # Вывод текущего состояния поля
        grid = update_grid(grid)
        time.sleep(delay) # Задержка

if __name__ == "__main__":
    game_of_life()
