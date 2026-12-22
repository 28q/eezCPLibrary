#include "../fast/convolution/BoundedMonotoneMinPlus.hpp"
#include "../tests/bounded_monotone_sparse_curvature_fixtures.hpp"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <iostream>
#include <stdexcept>
#include <string>
#include <sys/resource.h>

int main(int argc, char** argv) {
    using namespace curvature_fixture;
    if (argc != 5) return 1;
    const int n = std::stoi(argv[1]), m = std::stoi(argv[2]), mode = std::stoi(argv[3]);
    const U seed = std::stoull(argv[4]);
    if (n <= 0 || m <= 0 || n > 2'000'000 || m > 2'000'000 || mode < 240 || mode > 250) return 1;
    const auto [a, b] = make(n, m, mode, seed);
    const auto cpu_ms = [] {
        timespec x{};
        if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &x)) throw std::logic_error("clock");
        return 1000.0 * double(x.tv_sec) + .000001 * double(x.tv_nsec);
    };
    const auto wall = std::chrono::steady_clock::now();
    const double cpu = cpu_ms();
    const auto c = eez::fast::bounded_monotone_min_plus(a, b);
    const double t = cpu_ms() - cpu;
    const auto elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - wall).count();
    rusage rss{};
    getrusage(RUSAGE_SELF, &rss);
    for (int s = 0; s <= 192; ++s) {
        const int k = int(I(s) * (n + m - 2) / 192);
        I brute = I(1) << 120;
        for (int i = std::max(0, k + 1 - m); i < std::min(n, k + 1); ++i)
            brute = std::min(brute, I(a[i]) + b[k - i]);
        if (brute != c[k]) throw std::logic_error("direct comparison failed");
    }
    U digest = 0;
    for (I x : c) digest = digest * 199999997 + U(x);
    std::cout << n << ',' << m << ',' << mode << ',' << seed << ',' << t << ','
              << elapsed << ',' << rss.ru_maxrss << ',' << digest << '\n';
}
