#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <sstream>
#include <limits>
#include <iomanip>
#include <algorithm>

using namespace std;

static const double EPS = 1e-12;

struct Edge {
    int to;
    int rev;
    double cap;
    Edge(int t, int r, double c) : to(t), rev(r), cap(c) {}
};

struct FlowNetwork {
    int n;
    vector<vector<Edge>> adj;

    FlowNetwork(int n_) : n(n_), adj(n_) {}

    void add_edge(int u, int v, double cap) {
        Edge fwd(v, (int)adj[v].size(), cap);
        Edge rev(u, (int)adj[u].size(), 0.0);
        adj[u].push_back(fwd);
        adj[v].push_back(rev);
    }

    pair<double,int> edmonds_karp(int s, int t) {
        double flow = 0.0;
        int iterations = 0;

        while (true) {
            vector<int> parent_v(n, -1);
            vector<int> parent_e(n, -1);
            queue<int> q;
            q.push(s);
            parent_v[s] = s;

            while (!q.empty() && parent_v[t] == -1) {
                int u = q.front(); q.pop();
                for (int ei = 0; ei < (int)adj[u].size(); ++ei) {
                    const Edge &e = adj[u][ei];
                    if (parent_v[e.to] == -1 && e.cap > EPS) {
                        parent_v[e.to] = u;
                        parent_e[e.to] = ei;
                        q.push(e.to);
                        if (e.to == t) break;
                    }
                }
            }

            if (parent_v[t] == -1) break;

            double add = numeric_limits<double>::infinity();
            for (int v = t; v != s; v = parent_v[v]) {
                int u = parent_v[v];
                const Edge &e = adj[u][parent_e[v]];
                add = min(add, e.cap);
            }

            for (int v = t; v != s; v = parent_v[v]) {
                int u = parent_v[v];
                int ei = parent_e[v];
                Edge &e = adj[u][ei];
                e.cap -= add;
                adj[v][e.rev].cap += add;
            }

            flow += add;
            iterations += 1;
        }

        return {flow, iterations};
    }
};

static inline string trim(const string &s) {
    size_t l = s.find_first_not_of(" \t\r\n");
    if (l == string::npos) return "";
    size_t r = s.find_last_not_of(" \t\r\n");
    return s.substr(l, r - l + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string first;
    while (true) {
        if (!getline(cin, first)) {
            cerr << "ошибка: пустой ввод\n";
            return 0;
        }
        first = trim(first);
        if (!first.empty() && first[0] != '#') break;
    }

    int n, m, s, t;
    {
        istringstream iss(first);
        if (!(iss >> n >> m >> s >> t)) {
            cerr << "ошибка: первая строка должна быть: n m s t (целые)\n";
            return 0;
        }
    }

    FlowNetwork g(n);

    int read = 0;
    while (read < m) {
        string line;
        if (!getline(cin, line)) {
            cerr << "ошибка: ожидалось ещё " << (m - read) << " строк(и) рёбер\n";
            return 0;
        }
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        istringstream iss(line);
        int u, v;
        double cap;
        if (!(iss >> u >> v >> cap)) {
            cerr << "ошибка в строке ребра #" << (read + 1) << ": нужно 'u v cap'\n";
            return 0;
        }
        if (!(0 <= u && u < n && 0 <= v && v < n)) {
            cerr << "ошибка: вершины должны быть в диапазоне [0, " << (n - 1) << "]\n";
            return 0;
        }
        if (cap < 0) {
            cerr << "ошибка: ёмкость должна быть неотрицательной\n";
            return 0;
        }
        g.add_edge(u, v, cap);
        ++read;
    }

    auto res = g.edmonds_karp(s, t);
    double max_flow = res.first;
    int iters = res.second;

    cout << "Вершин: " << n << "    Рёбер: " << m << "\n";
    cout << "Источник: " << s << "   Сток: " << t << "\n";
    cout.setf(std::ios::fmtflags(0), std::ios::floatfield);
    cout << setprecision(10);
    cout << "Максимальный поток: " << max_flow << "\n";
    cout << "Итераций усиления: " << iters << "\n";

    return 0;
}

/*
Пример ввода:
4 5 0 3
0 1 5
0 2 3
1 2 2
1 3 3
2 3 4
*/
