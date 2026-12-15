#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
#include "../daily/graph/CactusPathFold.hpp"

using M = std::array<std::uint64_t, 4>;
constexpr M id{1, 0, 0, 1};
constexpr auto add = [](M x, M y) {
    for (int j = 0; j < 4; ++j) x[j] = (x[j] + y[j]) % 101;
    return x;
};
constexpr auto mul = [](M x, M y) -> M {
    return {(x[0]*y[0]+x[1]*y[2])%101, (x[0]*y[1]+x[1]*y[3])%101,
            (x[2]*y[0]+x[3]*y[2])%101, (x[2]*y[1]+x[3]*y[3])%101};
};
using Fold = eez::daily::CactusPathFold<M, decltype(add), decltype(mul)>;

int main() {
    std::mt19937 rng(561012);
    int queries = 0;
    for (int step = 0; step < 2200; ++step) {
        const int n = int(rng() % 19);
        std::vector<Fold::Edge> es;
        const auto edge = [&](int u, int v) {
            M p, q;
            for (auto& x : p) x = rng() % 101;
            for (auto& x : q) x = rng() % 101;
            if (rng() & 1) es.push_back({u, v, p, q});
            else es.push_back({v, u, q, p});
        };
        for (int v = 1; v < n;) {
            const int u = int(rng() % v), type = int(rng() % 5);
            if (type == 0) { ++v; continue; }
            edge(u, v);
            int last = v++;
            if (type > 1) {
                for (int grow = 2; grow < type && v < n; ++grow) {
                    edge(last, v);
                    last = v++;
                }
                edge(last, u);
            }
        }
        std::vector<int> permutation(n);
        std::iota(permutation.begin(), permutation.end(), 0);
        std::shuffle(permutation.begin(), permutation.end(), rng);
        for (auto& e : es) { e.u = permutation[e.u]; e.v = permutation[e.v]; }
        std::shuffle(es.begin(), es.end(), rng);
        const Fold test(n, es, id, add, mul);
        for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v, ++queries) {
            M ans{};
            bool found = false;
            auto dfs = [&](auto&& self, int x, unsigned visited, M prefix) -> void {
                if (x == v) {
                    found = true;
                    ans = add(ans, prefix);
                    return;
                }
                for (auto e : es) {
                    if (e.u != x && e.v != x) continue;
                    const int y = e.u == x ? e.v : e.u;
                    if (visited & (1U << y)) continue;
                    self(self, y, visited | (1U << y), mul(prefix, e.u == x ? e.uv : e.vu));
                }
            };
            dfs(dfs, u, 1U << u, id);
            const auto got = test.fold(u, v);
            assert(bool(got) == found && (!got || *got == ans));
        }
    }
    assert(queries > 200000);
    std::cout << queries << " exhaustive pairs across planted cactus forests\n";
    for (const auto& bad : std::vector<std::vector<Fold::Edge>>{
        { {0,0,id,id} },
        { {0,1,id,id},{1,0,id,id},{0,1,id,id} },
        { {0,1,id,id},{1,2,id,id},{2,0,id,id},{1,3,id,id},{3,0,id,id} }
    }) {
        try { (void)Fold(4, bad, id, add, mul); assert(false); }
        catch (const std::invalid_argument&) {}
    }
    try { (void)Fold(0, {}, id, add, mul).fold(0, 0); assert(false); }
    catch (const std::out_of_range&) {}
    constexpr int n = 200000;
    std::vector<Fold::Edge> es;
    es.reserve(n);
    for (int v = 1; v < n; ++v) es.push_back({v-1, v, id, id});
    assert(Fold(n, es, id, add, mul).fold(5, n-1) == id);
    es.push_back({0,n-1,id,id});
    assert(Fold(n, es, id, add, mul).fold(5, n-1) == add(id,id));
    assert(Fold(n, es, id, add, mul).fold(n-1, 5) == add(id,id));
}
