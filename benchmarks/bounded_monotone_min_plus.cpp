#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <sys/resource.h>
#include <vector>

using V = std::vector<std::int64_t>;
using I = __int128_t;

std::pair<V, V> input(int n, int m, int mode, std::uint64_t seed) {
    V a(n), b(m);
    std::mt19937_64 rng(seed);
    const auto make = [&](V& x) {
        for (int i = 0; i < int(x.size()); ++i) {
            const auto prev = i ? x[i - 1] : 0;
            switch (mode) {
                case 0: x[i] = prev + i / 50000; break; // convex with three slope changes
                case 1: x[i] = prev + (i % 391 == 0 ? std::int64_t(rng() % 800 + 1) : 0); break;
                case 2: x[i] = 3LL * i + rng() % 3; break;
                case 3: x[i] = prev + rng() % 3; break;
                case 4: x[i] = rng() % (2 * x.size()); break;
                case 5: x[i] = prev + ((i / 4096) % 2 == 0 ? rng() % 2 : rng() % 4); break;
                case 6: x[i] = 2LL * i + rng() % 61; break;
                case 7: x[i] = prev + ((i / 89) % 5) * 2 + rng() % 3; break;
                case 8: x[i] = prev + ((i & 1) ? 151 + rng() % 10 : 1 + rng() % 10); break;
                case 9: x[i] = prev + ((i & 63) == 0 ? 1 + rng() % 1000 : rng() % 3); break;
                case 10: x[i] = 3LL * i + int(i % 3 == 0); break;
                case 11: x[i] = prev + rng() % 11; break;
                case 12: x[i] = 163LL * i + (i % 17 < 5 ? 0 : 70 + rng() % 83); break;
                case 13: x[i] = 163LL * i + (i % 53 < 5 ? 0 : 70 + rng() % 83); break;
                case 14: x[i] = i + std::max(0, 48 - std::abs(i % 151 - 75)); break;
                case 15: x[i] = 163LL * i + (i % 17 < 5 && i != 12342 ? 0 : 70 + rng() % 83); break;
                case 16: x[i] = 163LL * i + (i % 193 < 5 ? 0 : 70 + rng() % 83); break;
                default: throw std::invalid_argument("mode must be in [0,16]");
            }
        }
        if (mode == 4 || mode == 6) std::sort(x.begin(), x.end());
    };
    make(a); make(b);
    return {a, b};
}

I independent(const V& a, const V& b, int k) {
    const int l = std::max(0, k + 1 - int(b.size())), r = std::min(int(a.size()), k + 1);
    I res = I(1) << 100;
    for (int i = l; i < r; ++i) res = std::min(res, I(a[i]) + b[k - i]);
    return res;
}

// One cache-contiguous, reversed RHS scan per output and a scalar reduction
// the compiler can vectorize. This is exact on this benchmark's nonnegative
// input family, rather than a wider or unoptimized stand-in baseline.
std::vector<I> dense(const V& a, const V& b) {
    std::vector<std::uint32_t> x(a.begin(), a.end()), y(b.rbegin(), b.rend());
    const int n = int(x.size()), m = int(y.size()), len = n + (m - 1);
    std::vector<I> c(len);
    for (int k = 0; k < len; ++k) {
        const int offset = m - 1 - k, l = std::max(0, -offset), r = std::min(n, k + 1);
        std::uint32_t v = std::numeric_limits<std::uint32_t>::max();
        for (int i = l; i < r; ++i) v = std::min(v, x[i] + y[i + offset]);
        c[k] = v;
    }
    return c;
}

int main(int argc, char** argv) {
    if (argc < 4 || argc > 6) return 1;
    const int n = std::stoi(argv[1]), mode = std::stoi(argv[2]);
    const auto seed = std::stoull(argv[3]);
    const int m = argc >= 5 ? std::stoi(argv[4]) : n;
    if (n <= 0 || m <= 0 || n > 2000000 || m > 2000000) return 2;
    const bool quadratic = argc == 6 && std::string(argv[5]) == "dense";
    const auto [a, b] = input(n, m, mode, seed);
    if (std::uint64_t(a.back()) + std::uint64_t(b.back()) > std::numeric_limits<std::uint32_t>::max())
        throw std::overflow_error("comparison exceeds baseline arithmetic");
    const auto t0 = std::chrono::steady_clock::now();
    const auto z = quadratic ? dense(a, b) : eez::fast::bounded_monotone_min_plus(a, b);
    const auto t1 = std::chrono::steady_clock::now();
    for (int i = 0; i <= 240; ++i) {
        const int k = std::int64_t(i) * (n + m - 2) / 240;
        if (z[k] != independent(a, b, k)) return 3;
    }
    std::uint64_t checksum = 0;
    for (const auto v : z) checksum = checksum * 199999997 + std::uint64_t(v);
    rusage r{};
    getrusage(RUSAGE_SELF, &r);
    std::cout << n << ',' << m << ',' << mode << ',' << seed << ','
              << (quadratic ? "dense" : "auto") << ','
              << std::chrono::duration<double>(t1 - t0).count() << ','
              << r.ru_maxrss << ',' << checksum << '\n';
}
