// mm_bench.cpp
// Наивное и многопоточное умножение матриц C = A * B.
// Разбиение по строкам C, заранее строим BT = B^T.
// Размеры: 32, 128, 512, 1024 (по 10 запусков каждый).
// Аргументы: [threads] [verify_small](0/1)
//   threads        — кол-во потоков (по умолчанию hardware_concurrency()).
//   verify_small   — сверка результатов на размере 32 (по умолчанию 0).

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <iostream>
#include <random>
#include <thread>
#include <vector>

using namespace std;

using Clock = chrono::high_resolution_clock;

static inline void mult_serial(
    const double* A, const double* BT, double* C, int n)
{
    for (int i = 0; i < n; ++i) {
        const double* Ai = A + size_t(i) * n;
        double* Ci = C + size_t(i) * n;
        for (int j = 0; j < n; ++j) {
            const double* BTj = BT + size_t(j) * n;
            double s = 0.0;
            for (int k = 0; k < n; ++k) {
                s += Ai[k] * BTj[k];
            }
            Ci[j] = s;
        }
    }
}

struct Range { int beg, end; };

static inline void mult_range(
    const double* A, const double* BT, double* C, int n, Range r)
{
    for (int i = r.beg; i < r.end; ++i) {
        const double* Ai = A + size_t(i) * n;
        double* Ci = C + size_t(i) * n;
        for (int j = 0; j < n; ++j) {
            const double* BTj = BT + size_t(j) * n;
            double s = 0.0;
            for (int k = 0; k < n; ++k) {
                s += Ai[k] * BTj[k];
            }
            Ci[j] = s;
        }
    }
}

static inline void mult_parallel(
    const double* A, const double* BT, double* C, int n, unsigned threads)
{
    if (threads <= 1) {
        mult_serial(A, BT, C, n);
        return;
    }
    vector<thread> pool;
    pool.reserve(threads);
    int chunk = (n + int(threads) - 1) / int(threads);
    for (unsigned t = 0; t < threads; ++t) {
        int beg = int(t) * chunk;
        int end = min(n, beg + chunk);
        if (beg >= end) break;
        pool.emplace_back([=]() {
            mult_range(A, BT, C, n, {beg, end});
        });
    }
    for (auto& th : pool) th.join();
}

static inline void transpose(const double* B, double* BT, int n)
{
    for (int i = 0; i < n; ++i) {
        const double* Bi = B + size_t(i) * n;
        for (int j = 0; j < n; ++j) {
            BT[j * size_t(n) + i] = Bi[j];
        }
    }
}

static double linf_diff(const double* X, const double* Y, int n)
{
    double m = 0.0;
    size_t N = size_t(n) * n;
    for (size_t i = 0; i < N; ++i) m = max(m, abs(X[i] - Y[i]));
    return m;
}

int main(int argc, char** argv)
{
    unsigned threads = thread::hardware_concurrency();
    bool verify_small = false;
    if (argc >= 2) threads = max(1u, (unsigned)stoi(argv[1]));
    if (argc >= 3) verify_small = (stoi(argv[2]) != 0);

    vector<int> sizes = {32, 128, 512, 1024};
    const int iters = 10;

    mt19937_64 rng(42);
    uniform_real_distribution<double> dist(-1.0, 1.0);

    cout << "#threads=" << threads << "\n";
    cout << "size,mode,iter,time_ms\n";

    for (int n : sizes) {
        size_t N = size_t(n) * n;
        vector<double> A(N), B(N), BT(N), C(N), Cpar(N);

        for (size_t i = 0; i < N; ++i) {
            A[i] = dist(rng);
            B[i] = dist(rng);
        }
        transpose(B.data(), BT.data(), n);

        // --- serial ---
        for (int it = 0; it < iters; ++it) {
            fill(C.begin(), C.end(), 0.0);
            auto t0 = Clock::now();
            mult_serial(A.data(), BT.data(), C.data(), n);
            auto t1 = Clock::now();
            double ms = chrono::duration<double, milli>(t1 - t0).count();
            cout << n << ",serial," << it << "," << ms << "\n";
        }

        // --- parallel ---
        for (int it = 0; it < iters; ++it) {
            fill(Cpar.begin(), Cpar.end(), 0.0);
            auto t0 = Clock::now();
            mult_parallel(A.data(), BT.data(), Cpar.data(), n, threads);
            auto t1 = Clock::now();
            double ms = chrono::duration<double, milli>(t1 - t0).count();
            cout << n << ",parallel," << it << "," << ms << "\n";
        }

        if (verify_small && n == 32) {
            double err = linf_diff(C.data(), Cpar.data(), n);
            cerr << "[verify 32x32] L_inf diff = " << err << "\n";
        }
    }
    return 0;
}
