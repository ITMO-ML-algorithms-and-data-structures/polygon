# =============================================================================
# ФАЙЛ: entrypoint/main.py
# ЯЗЫК/СТЕК: CPython + numpy + Pillow. (Без scipy, без opencv.)
#
# НАЗНАЧЕНИЕ МОДУЛЯ
#   Найти яблоко на изображении apple.png по простому цветовому правилу,
#   оставить крупнейшую связную компоненту как GT-маску, построить
#   накрывающий её эллипс (по ковариации), сравнить их метрикой IoU и
#   сохранить визуализации.
#
# КЛАССЫ
#   В этом файле КЛАССОВ НЕТ. Работа организована как набор простых функций.
#
# ИДЕЯ РЕШЕНИЯ
#   1) Сегментация: перевод в HSV + фильтр «красных» оттенков с порогами по
#      насыщенности/яркости. В качестве страховки — проверка «красноты» в RGB.
#      Далее берём крупнейшую связную компоненту (4-соседство).
#   2) Эллипс: считаем центр масс маски, ковариацию 2×2, берём её
#      собственные пары (направления/дисперсии). Находим максимальное
#      Махаланобисово расстояние d^2 до точек маски и растягиваем полуоси:
#           a = sqrt(λ_max * max_d2), b = sqrt(λ_min * max_d2).
#   3) IoU: сравниваем бинарную GT-маску и маску эллипса.
#   4) Визуализация: рисуем контур эллипса поверх исходного изображения.
#

import os
import math
import numpy as np
from typing import Tuple, List
from PIL import Image, ImageDraw


def _load_image() -> Image.Image:
    """
    Назначение:
        Загрузить исходное изображение apple.png (RGB).

    Идея:
        Ищем файл в нескольких «кандидатах» рядом с entrypoint/ и из cwd.

    Реализация:
        Перебираем пути и возвращаем Pillow-изображение в режиме RGB.
        Если файл не найден — бросаем FileNotFoundError.

    Возвращает:
        PIL.Image.Image — загруженная картинка в RGB.
    """
    # Пытаемся найти apple.png рядом с репо и из cwd
    here = os.path.dirname(__file__)
    cand = [
        os.path.join(here, "..", "apple.png"),
        os.path.join(here, "apple.png"),
        "apple.png",
    ]
    for p in cand:
        if os.path.exists(p):
            return Image.open(p).convert("RGB")
    raise FileNotFoundError("apple.png не найден (ожидалось рядом с entrypoint/).")


def _segment_apple(img: Image.Image) -> np.ndarray:
    """
    Назначение:
        Построить бинарную маску яблока по цвету.

    Идея:
        Красные оттенки детектируем в HSV по диапазону hue и порогам S/V,
        а также страхуемся простым правилом «R существенно больше G и B» в RGB.
        После этого оставляем только крупнейшую связную компоненту.

    Реализация:
        - Конвертируем в HSV через Pillow, считаем H∈[0,360), S,V∈[0,1].
        - Формируем две маски (HSV и RGB), объединяем логическим ИЛИ.
        - Выделяем крупнейшую компоненту функцией _largest_component.

    Аргументы:
        img : PIL.Image.Image — входное изображение RGB.

    Возвращает:
        np.ndarray (bool, H×W) — бинарная маска яблока.
    """
    arr = np.asarray(img)
    HxW = arr.shape[:2]  # не используется далее, но остаётся как подсказка формы

    # HSV через Pillow
    hsv = img.convert("HSV")
    hsv_arr = np.asarray(hsv).astype(np.float32)
    H = hsv_arr[..., 0] * (360.0 / 255.0)
    S = hsv_arr[..., 1] / 255.0
    V = hsv_arr[..., 2] / 255.0

    # "красные" тона + насыщенность/яркость
    mask_hsv = (((H < 25.0) | (H > 335.0)) & (S > 0.35) & (V > 0.20))

    # страховка по "красноте" в RGB
    R = arr[..., 0].astype(np.float32)
    G = arr[..., 1].astype(np.float32)
    B = arr[..., 2].astype(np.float32)
    mask_rgb = (R > 1.15 * G) & (R > 1.15 * B) & (R > 60.0)

    M = (mask_hsv | mask_rgb)

    # берём крупнейшую связную компоненту (4-соседство)
    M = _largest_component(M)
    return M


def _largest_component(M: np.ndarray) -> np.ndarray:
    """
    Назначение:
        Оставить только крупнейшую связную компоненту True-пикселей.

    Идея:
        Прямолинейный обход всех стартовых точек и итеративный DFS со
        стеком по 4-соседям.

    Реализация:
        - Если маска пустая — возвращаем её как есть.
        - Для каждого непросмотренного True запускаем DFS, накапливаем
          список координат компоненты и помним максимальную по размеру.

    Аргументы:
        M : np.ndarray (bool, H×W) — исходная маска.

    Возвращает:
        np.ndarray (bool, H×W) — маска только с наибольшей компонентой.
    """
    h, w = M.shape
    vis = np.zeros_like(M, dtype=bool)
    best_cnt, best_coords = 0, None

    # быстрый выход, если маска пустая
    if not M.any():
        return M

    # итеративный DFS (стек)
    for y in range(h):
        row = M[y]
        for x in range(w):
            if row[x] and not vis[y, x]:
                stack: List[Tuple[int, int]] = [(y, x)]
                vis[y, x] = True
                coords: List[Tuple[int, int]] = [(y, x)]
                while stack:
                    cy, cx = stack.pop()
                    for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        ny, nx = cy + dy, cx + dx
                        if 0 <= ny < h and 0 <= nx < w and M[ny, nx] and not vis[ny, nx]:
                            vis[ny, nx] = True
                            stack.append((ny, nx))
                            coords.append((ny, nx))
                if len(coords) > best_cnt:
                    best_cnt, best_coords = len(coords), coords

    out = np.zeros_like(M, dtype=bool)
    if best_coords:
        ys, xs = zip(*best_coords)
        out[np.array(ys), np.array(xs)] = True
    return out


def _ellipse_from_mask(M: np.ndarray) -> Tuple[float, float, float, float, float]:
    """
    Назначение:
        Построить повёрнутый эллипс, накрывающий маску.

    Идея:
        Центр эллипса — центр масс маски. Направления осей — собственные
        векторы ковариации координат (principal components, 2D).
        Радиусы (полуоси) получаем из собственных значений и максимального
        Махаланобисова расстояния до точек маски.

    Реализация:
        - Собираем X = [[x - cx], [y - cy]] (размер 2×N), считаем cov = XX^T / N.
        - Находим Σ^{-1}, считаем d^2_i = (x_i - μ)^T Σ^{-1} (x_i - μ).
        - Пусть max_d2 = max_i d^2_i. Тогда a = sqrt(λ_max * max_d2),
          b = sqrt(λ_min * max_d2), угол — аргумент собственного вектора
          при λ_max.

    Аргументы:
        M : np.ndarray (bool, H×W) — бинарная маска.

    Возвращает:
        (cx, cy, a, b, angle_rad):
            cx, cy  — центр,
            a, b    — полуоси (a ≥ b по построению),
            angle   — угол поворота в радианах (ось a относительно оси X).
    """
    ys, xs = np.nonzero(M)
    if len(xs) == 0:
        raise RuntimeError("Пустая маска — не из чего строить эллипс.")

    cx = xs.mean()
    cy = ys.mean()

    X = np.stack([xs - cx, ys - cy], axis=0)  # 2xN
    # ковариация 2x2
    cov = (X @ X.T) / X.shape[1]
    cov += np.eye(2) * 1e-6  # регуляризация от вырождения
    inv_cov = np.linalg.inv(cov)

    # max d^2 по точкам маски
    # d^2 = (x-μ)^T Σ^{-1} (x-μ)
    d2 = np.sum((X.T @ inv_cov) * X.T, axis=1)
    max_d2 = float(d2.max())

    # собственные значения/векторы для полуосей и угла
    evals, evecs = np.linalg.eigh(cov)
    order = np.argsort(evals)[::-1]
    evals = evals[order]
    evecs = evecs[:, order]

    a = math.sqrt(evals[0] * max_d2)  # большая полуось
    b = math.sqrt(evals[1] * max_d2)  # малая полуось
    vx, vy = evecs[:, 0]
    angle = math.atan2(vy, vx)

    return cx, cy, a, b, angle


def _ellipse_mask(
    shape: Tuple[int, int],
    cx: float,
    cy: float,
    a: float,
    b: float,
    angle: float
) -> np.ndarray:
    """
    Назначение:
        Синтезировать булеву маску пикселей, попадающих внутрь заданного эллипса.

    Идея:
        Для каждой пиксельной координаты применяем поворот в систему эллипса
        и проверяем стандартное уравнение: (x/a)^2 + (y/b)^2 ≤ 1.

    Реализация:
        - Формируем сетку координат yy, xx.
        - Вычитаем центр, поворачиваем на -angle.
        - Считаем d^2 и сравниваем с 1.

    Аргументы:
        shape : (H, W) — форма выходной маски,
        cx,cy : float  — центр эллипса,
        a,b   : float  — полуоси,
        angle : float  — угол поворота (рад).

    Возвращает:
        np.ndarray (bool, H×W) — маска эллипса.
    """
    h, w = shape
    yy, xx = np.mgrid[0:h, 0:w]
    # поворот координат: применим формулу d^2 <= 1 в системе эллипса
    cos_t = math.cos(angle)
    sin_t = math.sin(angle)
    x = xx - cx
    y = yy - cy
    xr =  cos_t * x + sin_t * y
    yr = -sin_t * x + cos_t * y
    d2 = (xr * xr) / (a * a + 1e-12) + (yr * yr) / (b * b + 1e-12)
    return d2 <= 1.0


def _draw_ellipse(
    img: Image.Image,
    cx: float,
    cy: float,
    a: float,
    b: float,
    angle: float,
    color=(255, 0, 0),
    width=3
) -> Image.Image:
    """
    Назначение:
        Нарисовать повёрнутый эллипс на изображении (контуром).

    Идея:
        Сэмплируем параметры t∈[0,2π) равномерно и строим полилинию
        по точкам параметрического эллипса, повернутого на angle.

    Реализация:
        - Генерируем steps точек (x=a cos t, y=b sin t).
        - Поворачиваем и сдвигаем к (cx,cy).
        - Проводим линию через все точки и замыкаем её.

    Аргументы:
        img   : PIL.Image.Image — картинка для рисования,
        cx,cy : float — центр,
        a,b   : float — полуоси,
        angle : float — угол поворота (рад),
        color : tuple — цвет контура,
        width : int   — толщина линии.

    Возвращает:
        PIL.Image.Image — изображение с нарисованным эллипсом.
    """
    draw = ImageDraw.Draw(img)
    pts = []
    steps = 360
    cos_t, sin_t = math.cos(angle), math.sin(angle)
    for t in np.linspace(0, 2 * math.pi, steps, endpoint=False):
        x = a * math.cos(t)
        y = b * math.sin(t)
        xr = x * cos_t - y * sin_t
        yr = x * sin_t + y * cos_t
        pts.append((cx + xr, cy + yr))
    draw.line(pts + [pts[0]], fill=color, width=width)
    return img


def _iou(mask_a: np.ndarray, mask_b: np.ndarray) -> float:
    """
    Назначение:
        Посчитать IoU (Jaccard) двух бинарных масок.

    Идея:
        IoU = |A∩B| / |A∪B|. Если объединение пусто — вернуть 0.

    Реализация:
        Используем логические операции numpy и суммируем True как int64.

    Аргументы:
        mask_a, mask_b : np.ndarray(bool, H×W)

    Возвращает:
        float — значение IoU в [0,1].
    """
    inter = np.logical_and(mask_a, mask_b).sum(dtype=np.int64)
    union = np.logical_or(mask_a, mask_b).sum(dtype=np.int64)
    return float(inter) / float(union) if union else 0.0


def main() -> None:
    """
    Назначение:
        Склеить весь конвейер: загрузка → сегментация → эллипс →
        сравнение → визуализация и сохранение результатов.

    Реализация:
        - Читаем изображение.
        - Строим GT-маску яблока (_segment_apple).
        - Строим накрывающий эллипс (_ellipse_from_mask).
        - Синтезируем маску эллипса и считаем IoU.
        - Рисуем эллипс поверх исходника и сохраняем два PNG:
          apple_ellipse.png (контур) и apple_mask.png (GT-маска).
        - Печатаем IoU и пути сохранения.
    """
    img = _load_image()
    M = _segment_apple(img)              # GT-маска яблока по цвету + largest CC
    cx, cy, a, b, angle = _ellipse_from_mask(M)
    Emask = _ellipse_mask(M.shape, cx, cy, a, b, angle)
    iou = _iou(M, Emask)

    # Сохраняем визуализацию
    vis = img.copy()
    vis = _draw_ellipse(vis, cx, cy, a, b, angle, color=(255, 0, 0), width=3)

    out_dir = os.getcwd()
    vis_path = os.path.join(out_dir, "apple_ellipse.png")
    mask_vis = Image.fromarray((M * 255).astype(np.uint8))
    mask_path = os.path.join(out_dir, "apple_mask.png")

    vis.save(vis_path)
    mask_vis.save(mask_path)

    print(f"IoU(ellipse vs mask) = {iou:.6f}")
    print(f"Saved: {vis_path}")
    print(f"Saved: {mask_path}")


if __name__ == "__main__":
    main()
