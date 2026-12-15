#include "../daily/convolution/ConvexKernelMin.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using X = std::int64_t;
using I = __int128_t;

static std::size_t rows, uncovered, ties;
static void check(const std::vector<X>& sources, const std::vector<X>& costs,
                  const std::vector<X>& targets, const std::vector<X>& kernel, X first) {
    const auto got = convex_kernel_min(sources, costs, targets, kernel, first);
    assert(got.size() == targets.size());
    for (std::size_t i = 0; i < targets.size(); ++i) {
        std::optional<ConvexKernelMinimum> expected;
        bool tied = false;
        for (std::size_t j = 0; j < sources.size(); ++j) {
            const I t = I(targets[i]) - sources[j] - first;
            if (t < 0 || t >= I(kernel.size())) continue;
            const I v = I(costs[j]) + kernel[static_cast<std::size_t>(t)];
            if (!expected || v < expected->value) {
                expected = ConvexKernelMinimum{v, j};
                tied = false;
            } else if (v == expected->value) tied = true;
        }
        assert(got[i] == expected);
        ++rows;
        uncovered += !expected;
        ties += tied;
    }
}

int main() {
    std::mt19937_64 rng(736662);
    constexpr auto L = std::numeric_limits<X>::min(), H = std::numeric_limits<X>::max();
    check({L, L, L+2, H-2, H}, {H, H, L, H, L}, {L, L+1, H-1, H}, {L, -1, H}, H-1);
    check({L, L+1, 0, H-2, H}, {H, L, H, L, L}, {L, 0, H}, {H, -1, L}, L);
    check({L, H}, {L, H}, {L, H}, {L}, 0);
    check({L, H}, {L, H}, {L, H}, {H}, 0);
    check({}, {}, {L, 0, H}, {4}, 0);
    check({L, H}, {L, H}, {L, 0, H}, {}, H);
    for (int t = 0; t < 9000; ++t) {
        const auto n = rng() % 40, m = rng() % 43, k = rng() % 29;
        std::vector<X> x(n), y(m), b(n), a;
        const X low = t % 3 ? -40 : -5, width = t % 3 ? 81 : 11;
        for (X& e : x) e = low + X(rng() % width);
        for (X& e : y) e = low + X(rng() % width);
        for (X& e : b) e = low + X(rng() % width);
        std::sort(x.begin(), x.end());
        std::sort(y.begin(), y.end());
        X slope = -17, v = 5;
        for (std::size_t i = 0; i < k; ++i) {
            a.push_back(v);
            slope += X(rng() % 3);
            v += slope;
        }
        check(x, b, y, a, X(rng() % 19) - 9);
        if (t % 7 == 0) {
            const auto c = minplus_convex_arbitrary(a, b);
            if (a.empty() || b.empty()) assert(c.empty());
            else {
                assert(c.size() == a.size() + b.size() - 1);
                for (std::size_t i = 0; i < c.size(); ++i) {
                    std::optional<I> best;
                    for (std::size_t j = 0; j < b.size(); ++j)
                        if (j <= i && i-j < a.size()) {
                            const I q = I(a[i-j]) + b[j];
                            if (!best || q < *best) best = q;
                        }
                    assert(c[i] == *best);
                }
            }
        }
    }
    constexpr int n = 524288;
    std::vector<X> x(n), y(n), b(n), a(n);
    for (X i = 0; i < n; ++i) { x[i] = 2*i; y[i] = 2*i + 1; a[i] = i*i; }
    const auto large = convex_kernel_min(x, b, y, a, 0);
    for (int i = 0; i < n; ++i) assert((large[i] == ConvexKernelMinimum{1, std::size_t(i)}));

    bool bad = false;
    try { (void)minplus_convex_arbitrary(std::vector<X>{H, L, L}, std::vector<X>{0}); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(!bad); // Differences of size 2^64-1 still increase.
    try { (void)minplus_convex_arbitrary(std::vector<X>{L, H, H}, std::vector<X>{0}); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)convex_kernel_min(std::vector<X>{2, 1}, std::vector<X>{0, 0}, {}, {}, 0); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)convex_kernel_min(std::vector<X>{1}, {}, {}, {}, 0); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    std::cout << rows << " explicit scan rows (" << uncovered << " uncovered, " << ties << " tied)\n";
}
