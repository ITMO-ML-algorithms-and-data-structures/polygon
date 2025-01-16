library(ggplot2)



x_bfs <- c(10, 20, 30, 40, 50, 60, 70, 80, 90)
y_bfs <- c(93, 152, 201, 278, 334, 396, 453, 512, 573)  

x_dfs <- c(10, 20, 30, 40, 50, 60, 70, 80, 90)
y_dfs <- c(20, 35, 57, 72, 98, 125, 165, 200, 255)  

x_dijkstra <- c(10, 20, 30, 40, 50, 60, 70, 80, 90)
y_dijkstra <- c(307, 412, 607, 812, 1001, 1180, 1321, 1542, 1723)  


data <- data.frame(
  x = c(x_bfs, x_dfs, x_dijkstra),
  y = c(y_bfs, y_dfs, y_dijkstra),
  Algorithm = rep(c("BFS", "DFS", "Dijkstra"), each = 9)
)


ggplot(data, aes(x = x, y = y, shape = Algorithm)) +
  geom_point(size = 3) +
  labs(title = "Время работы алгоритмов",
       x = "Размер входных данных",
       y = "Время работы (мс)") +
  theme_minimal() +
  theme(text = element_text(size = 14)) +
  scale_y_continuous(labels = scientific, breaks = seq(0, 3500, by = 80))