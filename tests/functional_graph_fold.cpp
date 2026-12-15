#include "../daily/graph/FunctionalGraphFold.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <functional>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

using eez::daily::FunctionalGraphFold;
using U = std::uint64_t;
using M = std::array<U, 4>;
constexpr M id{1, 0, 0, 1};

static M product(M a, M b) {
    return {a[0]*b[0] + a[1]*b[2], a[0]*b[1] + a[1]*b[3],
            a[2]*b[0] + a[3]*b[2], a[2]*b[1] + a[3]*b[3]};
}

int main() {
    std::mt19937_64 rng(998881);
    for (int it = 0; it < 1100; ++it) {
        const int n = 1 + rng() % 90;
        std::vector<int> f(n);
        std::vector<M> labels(n);
        for (int i = 0; i < n; ++i) {
            f[i] = rng() % n;
            labels[i] = it % 2 ? M{rng(), rng(), rng(), rng()} : M{1, rng(), 0, 1};
        }
        const FunctionalGraphFold graph(std::span<const int>(f), std::span<const M>(labels), id, product);
        std::vector<std::vector<int>> jump{f};
        std::vector<std::vector<M>> fold{labels};
        for (int b = 1; b < 64; ++b) {
            jump.emplace_back(n);
            fold.emplace_back(n);
            for (int v = 0; v < n; ++v) {
                const int w = jump[b-1][v];
                jump[b][v] = jump[b-1][w];
                fold[b][v] = product(fold[b-1][v], fold[b-1][w]);
            }
        }
        for (int q = 0; q < 100; ++q) {
            const int from = rng() % n, target = rng() % n;
            const U k = q % 5 == 0 ? rng() % n : q % 5 == 1 ? ~U(0) : rng();
            int at = from;
            M expected = id;
            for (int b = 0; b < 64; ++b) if ((k >> b) & 1) {
                expected = product(expected, fold[b][at]);
                at = jump[b][at];
            }
            assert(graph.jump(from, k) == at && graph.fold(from, k) == expected);

            std::vector<int> first(n, -1);
            at = from;
            int visits = 0;
            while (first[at] == -1) { first[at] = visits++; at = f[at]; }
            const auto got = graph.occurrences(from, target);
            if (first[target] < 0) assert(!got);
            else {
                assert(got && got->first == U(first[target]));
                assert(got->period == U(first[target] < first[at] ? 0 : visits - first[at]));
            }
        }
    }
    constexpr int n = 200000;
    std::vector<int> f(n);
    std::vector<U> labels(n, 1);
    for (int i = 0; i < n; ++i) f[i] = i + 1;
    f.back() = n - 1;
    {
        const FunctionalGraphFold graph(std::span<const int>(f), std::span<const U>(labels), U(0), std::plus<>());
        for (int i = 1; i < n; i += 91) {
            assert(graph.jump(0, i) == i && graph.fold(0, i) == U(i));
            const auto v = graph.occurrences(0, i);
            assert(v && v->first == U(i) && !v->period);
        }
        assert(graph.jump(0, ~U(0)) == n - 1 && graph.fold(0, ~U(0)) == ~U(0));
        assert(!graph.occurrences(n - 1, n - 2));
    }
    f.back() = 0;
    {
        const FunctionalGraphFold graph(std::span<const int>(f), std::span<const U>(labels), U(0), std::plus<>());
        assert(graph.jump(n - 1, ~U(0)) == int((~U(0) % n + (n - 1)) % n));
        assert(graph.fold(n - 1, ~U(0)) == ~U(0));
        const auto v = graph.occurrences(n - 1, n - 2);
        assert(v && v->first == n - 1 && v->period == n);
    }
    const FunctionalGraphFold empty(std::span<const int>{}, std::span<const U>{}, U(0), std::plus<>());
    bool bad = false;
    try { (void)empty.jump(0, 0); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try {
        (void)FunctionalGraphFold(std::span<const int>(f), std::span<const U>{}, U(0), std::plus<>());
    } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    f[0] = -1;
    bad = false;
    try {
        (void)FunctionalGraphFold(std::span<const int>(f), std::span<const U>(labels), U(0), std::plus<>());
    } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
}
