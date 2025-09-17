
import sys
from typing import List, Tuple

EPS = 1e-9

class Simplex:
    def __init__(self, A: List[List[float]], b: List[float], c: List[float]):
        self.m = len(A)
        self.n = len(c)
        cols = self.n + self.m + 1
        self.a = [[0.0]*cols for _ in range(self.m+1)]
        for i in range(self.m):
            for j in range(self.n):
                self.a[i][j] = A[i][j]
            self.a[i][self.n + i] = 1.0   # slack
            self.a[i][self.n + self.m] = b[i]
        for j in range(self.n):
            self.a[self.m][j] = -c[j]      # maximize
        self.basis = [self.n + i for i in range(self.m)]

    def _pivot_col(self) -> int:
        q = -1
        best = EPS
        last = self.a[self.m]
        for j in range(len(last)-1):
            if last[j] > best:
                best = last[j]
                q = j
        return q

    def _pivot_row(self, q: int) -> int:
        p = -1
        best = 0.0
        for i in range(self.m):
            aj = self.a[i][q]
            if aj > EPS:
                ratio = self.a[i][self.n + self.m] / aj
                if p == -1 or ratio < best - 1e-15 or (abs(ratio-best) <= 1e-15 and self.basis[i] > self.basis[p]):
                    best = ratio
                    p = i
        return p

    def _do_pivot(self, p: int, q: int):
        div = self.a[p][q]
        self.a[p] = [v/div for v in self.a[p]]
        for i in range(self.m+1):
            if i == p: continue
            factor = self.a[i][q]
            if abs(factor) > EPS:
                self.a[i] = [self.a[i][j] - factor*self.a[p][j] for j in range(len(self.a[i]))]
        self.basis[p] = q

    def solve(self) -> Tuple[float, List[float]]:
        while True:
            q = self._pivot_col()
            if q == -1:
                break
            p = self._pivot_row(q)
            if p == -1:
                raise RuntimeError("LP is unbounded")
            self._do_pivot(p, q)
        x = [0.0]*self.n
        for i in range(self.m):
            if self.basis[i] < self.n:
                x[self.basis[i]] = self.a[i][self.n + self.m]
        opt = self.a[self.m][self.n + self.m]
        return opt, x

def solve_baryga(T: int, B: float):
    items = [
        ("ежедневник", 150.0, 400.0, 10.0, 0.15),
        ("нить",         50.0, 150.0, 20.0, 0.01),
        ("носки",        30.0, 100.0,  5.0, 0.05),
    ]
    I = len(items)
    alpha = [30.0/(it[3] + 30.0) for it in items]

    def idx_x(i,t): return i*T + t
    def idx_s(i,t): return I*T + i*T + t

    n_vars = 2*I*T
    A: List[List[float]] = []
    b: List[float] = []
    c = [0.0]*n_vars


    for i,(name,cost,price,tau,ret) in enumerate(items):
        for t in range(T):
            c[idx_s(i,t)] = price*(1.0-ret)
            c[idx_x(i,t)] = -cost


    for i,(name,cost,price,tau,ret) in enumerate(items):
        for t in range(T):
            row = [0.0]*n_vars
            row[idx_s(i,t)] += 1.0
            for k in range(t+1):
                row[idx_x(i,k)] += -alpha[i]
            for k in range(t):
                row[idx_s(i,k)] += alpha[i]*(1.0 - ret)
            A.append(row)
            b.append(0.0)


    for t in range(T):
        row = [0.0]*n_vars
        for i,(name,cost,price,tau,ret) in enumerate(items):
            row[idx_x(i,t)] = cost
        A.append(row)
        b.append(B)

    opt, x = Simplex(A,b,c).solve()

    # unpack
    X = [[0.0]*T for _ in range(I)]
    S = [[0.0]*T for _ in range(I)]
    for i in range(I):
        for t in range(T):
            X[i][t] = x[idx_x(i,t)]
            S[i][t] = x[idx_s(i,t)]

    end_inv = []
    for i,(name,cost,price,tau,ret) in enumerate(items):
        bought = sum(X[i])
        sold_net = (1.0 - ret)*sum(S[i])
        end_inv.append(max(0.0, bought - sold_net))

    return items, alpha, opt, X, S, end_inv

def main():
    B = 100000.0
    if len(sys.argv) >= 2:
        B = float(sys.argv[1])
    print(f"Бюджет на закупку в месяц: {B:.2f}\n")

    for T in (3,6,12):
        items, alpha, opt, X, S, end_inv = solve_baryga(T, B)
        print(f"=== Горизонт T={T} мес. ===")
        print(f"Оптимальная прибыль: {opt:.2f}\n")
        for i,(name,cost,price,tau,ret) in enumerate(items):
            print(f"Товар: {name}")
            print(f"  alpha={alpha[i]:.6f}, возвраты={ret*100:.2f}%")
            print("  Закупки:", " ".join(f"{v:.2f}" for v in X[i]))
            print("  Продажи:", " ".join(f"{v:.2f}" for v in S[i]))
            print(f"  Остаток к концу горизонта: {end_inv[i]:.2f}\n")
        # фактические траты по месяцам
        print("Фактические траты по месяцам:")
        for t in range(T):
            spend = sum(items[i][1]*X[i][t] for i in range(len(items)))
            print(f"  Месяц {t+1}: {spend:.2f} / {B:.2f}")
        print()

if __name__ == "__main__":
    main()
