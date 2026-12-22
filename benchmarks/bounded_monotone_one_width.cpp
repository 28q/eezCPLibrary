#include "../fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <sys/resource.h>
#include <utility>
#include <vector>

using V = std::vector<std::int64_t>;
using I = __int128_t;
using U = std::uint64_t;

int main(int argc, char** argv) {
    if (argc < 5 || argc > 6) return 1;
    const int n = std::stoi(argv[1]), m = std::stoi(argv[2]);
    const int mode = std::stoi(argv[3]);
    const auto seed = std::stoull(argv[4]);
    if (n < 1 || m < 1 || n > 2'000'000 || m > 2'000'000 || mode < 130 || mode > 137) return 1;
    std::mt19937_64 rng(seed);
    constexpr std::int64_t slope = 173;
    const auto narrow = [&](int size, int width) {
        V x(size);
        for (int i = 0; i < size; ++i) x[i] = slope * i + std::int64_t(rng() % unsigned(width + 1));
        return x;
    };
    const auto wide = [&](int size) {
        V x(size);
        const auto tri = [](int i, int p) { const int t = i % p; return std::min(t, p - 1 - t); };
        for (int i = 1; i < size; ++i) {
            if (mode == 130 || mode == 131 || mode == 137) x[i] = x[i - 1] + slope + std::int64_t(rng() % 101) - 50;
            if (mode == 132) x[i] = slope * i + 9 * tri(i + 100, 3031) + 3 * tri(i, 1193) + std::int64_t(rng() % 71);
            if (mode == 133) x[i] = (slope + 81) * i + std::int64_t(rng() % 57);
            if (mode == 134) x[i] = x[i - 1] + slope + (i % 5921 < 3500 ? 14 : -21) + std::int64_t(rng() % 41) - 20;
            if (mode == 135) x[i] = slope * i + 96 * std::max(0, 7 - std::abs(i - size / 2)) + std::int64_t(rng() % 21);
            if (mode == 136) x[i] = x[i - 1] + slope + std::int64_t(rng() % 141) - 70;
        }
        return x;
    };
    auto [a, b] = mode == 131 ? std::pair{wide(n), narrow(m, 17)} :
        mode == 136 ? std::pair{wide(n), wide(m)} :
        std::pair{narrow(n, mode == 130 ? 12 : 31), wide(m)};
    if (argc == 6 && std::string(argv[5]) == "wide") {
        for (auto* v : {&a, &b}) {
            const auto base = std::numeric_limits<std::int64_t>::max() - v->back() - 256;
            for (auto& x : *v) x += base;
        }
    }
    const auto cpu_ms = [] {
        timespec x{};
        if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &x)) throw std::logic_error("clock");
        return 1000.0 * double(x.tv_sec) + .000001 * double(x.tv_nsec);
    };
    const auto wall = std::chrono::steady_clock::now();
    const auto cpu = cpu_ms();
    const auto c = eez::fast::bounded_monotone_min_plus(a, b);
    const double t = cpu_ms() - cpu;
    const auto elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - wall).count();
    rusage rss{};
    getrusage(RUSAGE_SELF, &rss);
    for (int z = 0; z <= 240; ++z) {
        const int k = int(I(z) * (n + m - 2) / 240);
        I expected = I(1) << 110;
        for (int i = std::max(0, k + 1 - m); i < std::min(n, k + 1); ++i)
            expected = std::min(expected, I(a[i]) + b[k - i]);
        if (c[k] != expected) throw std::logic_error("direct comparison failed");
    }
    U digest = 0;
    for (auto x : c) digest = digest * 199999997 + U(x);
    std::cout << n << ',' << m << ',' << mode << ',' << seed << ',' << t << ','
              << elapsed << ',' << rss.ru_maxrss << ',' << digest << '\n';
}
