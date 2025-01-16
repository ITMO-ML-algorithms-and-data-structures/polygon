import numpy as np
from scipy.signal import convolve2d
import pygame as p
import time
import typing as tp
from pathlib import Path
import os


UPDATE_MASK = np.array([
	[1, 1, 1],
	[1, 0, 1],
	[1, 1, 1],
])


def read_figure(path: str) -> np.ndarray:
	with open(path) as file:
		lines = [line.strip().replace(' ', '') for line in file.readlines()]
		field = []
		for i, line in enumerate(lines):
			field.append([i == '1' for i in line])
			if i > 0 and len(lines[i - 1]) != len(line):
				raise ValueError('Lines from file should have equals lengths')
	
	return np.array(field)


class Game:
	def __init__(self, n: int, m: int) -> None:
		self.n = n
		self.m = m
		self.field = np.zeros((n, m), dtype=int)
		
	@staticmethod
	def read_from_file(path: str) -> 'Game':
		field = read_figure(path)
		
		game = Game(*field.shape)
		game.field = field
		return game
	
	def insert_construct(self, index: np.ndarray, construct: np.ndarray) -> None:
		y = (int(index[1]), int(index[1] + construct.shape[0]))
		x = (int(index[0]), int(index[0] + construct.shape[1]))
		if y[1] <= self.n and x[1] <= self.m:
			self.field[y[0]:y[1], x[0]:x[1]] = construct
	
	def update(self) -> None:
		count_alive = convolve2d(self.field, UPDATE_MASK, mode='same')
		self.field = (
				((self.field == 0) & (count_alive == 3)) |
				((self.field == 1) & (count_alive == 2)) |
				 ((self.field == 1) & (count_alive == 3))
		).astype(int)
		
	def __setitem__(self, index: tuple[int, int], value: int):
		self.field[int(index[1])][int(index[0])] = value
		
	def __str__(self) -> str:
		return '\n'.join([''.join(str(i) for i in row) for row in self.field])
		
		
class Visualize:
	def __init__(
			self, game: Game, width: tp.Optional[int], height: tp.Optional[int],
			k_cell_size: float = 0.01, constructors: bool = True
	) -> None:
		self.game = game
		self.size = (width, height)
		if width is not None:
			self.window = p.display.set_mode(self.size)
		else:
			self.window = p.display.set_mode((0, 0), p.FULLSCREEN)
			self.size = self.window.get_size()
		
		self.delta = np.array([0.0, 0.0])
		
		self.k_cell_size = k_cell_size
		self.cell_size = self.k_cell_size * min(self.size)
		
		p.display.set_caption('Game of Life')
		self.status = False
		self.draw = False
		self.draw_grid = False
		self.fps = 60
		
		self.arrow_dictionary = {
			p.K_w: (0, -1),
			p.K_UP: (0, -1),
			p.K_s: (0, 1),
			p.K_DOWN: (0, 1),
			p.K_a: (-1, 0),
			p.K_LEFT: (-1, 0),
			p.K_d: (1, 0),
			p.K_RIGHT: (1, 0),
		}
		for k, v in self.arrow_dictionary.items():
			self.arrow_dictionary[k] = np.array(list(v))
		
		self.DELTA_GAPS = np.array([
			self.game.m - round(self.size[0] / self.cell_size),
			self.game.n - round(self.size[1] / self.cell_size)
		])
		self.move_scale_const = 0.9
		self.move_scale_dict = {
			True: self.move_scale_const * (self.game.n * self.game.m) ** 0.5 / 200,
			False: self.move_scale_const,
		}
		
		if constructors:
			self.figures_path = Path('./figures')
			self.figures_path_dict = {
				p.K_1: 'glider1.txt',
				p.K_2: 'glider2.txt',
				p.K_3: 'glider3.txt',
				p.K_4: 'glider4.txt',
				p.K_5: 'glider_generator.txt',
				p.K_6: 'pulsar.txt',
				p.K_7: 'imba.txt',
			}
			for k, v in self.figures_path_dict.items():
				self.figures_path_dict[k] = read_figure(self.figures_path / v)
				
		else:
			self.figures_path_dict = None

	def convert_xy_to_index(self, xy: np.ndarray) -> tuple[int, int]:
		return np.round(xy / self.cell_size)
	
	@staticmethod
	def count_fps(delta_time: float) -> float:
		return 1 / delta_time
	
	def compute_move_scale(self) -> float:
		return self.move_scale_dict[self.status]
	
	def scale_delta(self, dxdy: np.ndarray):
		self.delta += dxdy
		self.delta = np.min([self.delta, self.DELTA_GAPS], axis=0)
		self.delta = np.max([self.delta, np.zeros(2)], axis=0)
	
	def run(self) -> None:
		last_update = time.time()
		res = None
		mouse = np.zeros(2)
		while True:
			# time.sleep(1 / (2 * self.fps))
			for event in p.event.get()[::-1]:
				
				if hasattr(event, 'pos'):
					mouse = np.array(event.pos)
					
				if event.type == p.QUIT:
					return
				
				if event.type == p.KEYUP:
					if self.arrow_dictionary.get(event.key, None) is not None:
						res = None
						break
						
				if event.type == p.MOUSEWHEEL:
					self.k_cell_size += 0.0001 * event.y
					self.k_cell_size = max([
						self.k_cell_size, 1 / min(self.game.m, self.game.n), 1 / (min(self.size) - 1),
					])
					last_cell_size = self.cell_size
					self.cell_size = self.k_cell_size * min(self.size)
					cs_delta = 1 / self.cell_size - 1 / last_cell_size
					
					self.DELTA_GAPS = np.array([
						self.game.m - round(self.size[0] / self.cell_size),
						self.game.n - round(self.size[1] / self.cell_size)
					])
					
					self.move_scale_const = (min(self.size) / self.cell_size) / 50
					self.move_scale_dict = {
						True: self.move_scale_const * (self.game.n * self.game.m) ** 0.5 / 200,
						False: self.move_scale_const,
					}
					
					self.scale_delta(-mouse * cs_delta)
					break
				
				if event.type == p.KEYDOWN:
					res = self.arrow_dictionary.get(event.key, None)
					
					figures_press = self.figures_path_dict.get(event.key, None)
					if figures_press is not None:
						index = (mouse + self.delta * self.cell_size) / self.cell_size
						self.game.insert_construct(index, figures_press)
					
					if event.key == p.K_SPACE:
						self.status ^= True
					elif event.key == p.K_ESCAPE:
						return
					elif event.key == p.K_c:
						self.game.field = np.zeros((self.game.n, self.game.m), dtype=int)
					elif event.key == p.K_g:
						self.draw_grid ^= True
					elif event.key == p.K_MINUS:
						self.fps = max(1, self.fps - 10)
					elif event.key == p.K_EQUALS:
						self.fps += 10
					
					break
					
				if event.type == p.MOUSEBUTTONUP:
					self.draw = False
				
				if event.type == p.MOUSEBUTTONDOWN and not self.status:
					self.draw = True
					
			if self.draw:
				index = (mouse + self.delta * self.cell_size) / self.cell_size
				self.game[index] = 1
				
			self.window.fill((0, 0, 0))
			
			move_scale = self.compute_move_scale()
			if res is not None:
				self.scale_delta(res * move_scale)
			
			y_gaps = (
				int(self.delta[1]),
				min(self.game.n, round(self.delta[1] + self.size[1] / self.cell_size)),
			)
			x_gaps = (
				int(self.delta[0]),
				min(self.game.m, round(self.delta[0] + self.size[0] / self.cell_size)),
			)

			if self.draw_grid:
				for x in range(*x_gaps):
					cc = round((x - self.delta[0]) * self.cell_size)
					p.draw.line(
						self.window,
						(50, 50, 50),
						(cc, 0),
						(cc, self.size[1]),
						1)
				for y in range(*y_gaps):
					cc = round((y - self.delta[1]) * self.cell_size)
					p.draw.line(
						self.window,
						(50, 50, 50),
						(0, cc),
						(self.size[0], cc),
						1,
					)
			
			if self.status and self.count_fps(time.time() - last_update) < self.fps:
				last_update = time.time()
				self.game.update()
			
			for y in range(*y_gaps):
				for x in range(*x_gaps):
					cc = (
						round((x - self.delta[0]) * self.cell_size) + 1,
						round((y - self.delta[1]) * self.cell_size) + 1
					)
					if self.game.field[y, x] == 0:
						continue
					p.draw.rect(self.window, (255, 255, 255), p.Rect(cc[0], cc[1], self.cell_size - 2, self.cell_size - 2))
			
			p.display.flip()
			
			
def main():
	p.init()
	n, m = 300, 600
	width, height = None, None
	game = Game(n, m)
	visualize = Visualize(game, width, height)
	visualize.run()
	
	
if __name__ == '__main__':
	main()