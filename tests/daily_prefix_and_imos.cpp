#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>
#include "../daily/data-structure/DifferenceArray.hpp"
#include "../daily/data-structure/PrefixSum.hpp"

using namespace eez::daily;
using ll = long long;

template<class Exception, class F>
void rejects(F f) {
    try { f(); }
    catch (const Exception&) { return; }
    assert(false);
}

struct Mod {
    int x = 0;
    explicit Mod(int y = 0) : x((y % 13 + 13) % 13) {}
    Mod& operator+=(Mod b) { x = (x + b.x) % 13; return *this; }
    Mod& operator-=(Mod b) { x = (x + 13 - b.x) % 13; return *this; }
};

int main() {
    std::mt19937 gen(771293);
    PrefixSum<ll> wide(std::vector<int>{std::numeric_limits<int>::max(), 5});
    assert(wide.sum(0, 2) == ll(std::numeric_limits<int>::max()) + 5);
    rejects<std::out_of_range>([&] { wide.sum(2, 1); });
    rejects<std::out_of_range>([&] { wide.prefix_sum(3); });
    rejects<std::out_of_range>([] { DifferenceArray<int>(3).add(3, 4, 1); });
    rejects<std::out_of_range>([] { DifferenceArray2D<int>(3, 4).add(0, 2, 3, 1, 1); });
    rejects<std::out_of_range>([] { PrefixSum2D(std::vector<std::vector<int>>(2, std::vector<int>(3))).sum(0, 0, 2, 4); });
    rejects<std::invalid_argument>([] { PrefixSum2D(std::vector<std::vector<int>>{{1}, {}}); });
    assert(PrefixSum2D(std::vector<std::vector<int>>{{1, 2, 3}, {4, 5, 6}}).sum(0, 1, 2, 3) == 16);

    DifferenceArray2D<Mod> mod(2, 2);
    mod.add(0, 0, 2, 2, Mod(-2));
    mod.add(0, 1, 2, 2, Mod(4));
    assert(PrefixSum2D(mod.materialize()).sum(0, 0, 2, 2).x == 0);
    auto bounds = [&](int n) {
        auto a = gen() % (n + 1), b = gen() % (n + 1);
        if (a > b) std::swap(a, b);
        return std::pair{a, b};
    };
    for (int n = 0; n <= 35; ++n) {
        DifferenceArray<ll> updates(n);
        std::vector<ll> direct(n);
        for (int k = 0; k < 200; ++k) {
            auto [l, r] = bounds(n);
            ll delta = int(gen() % 2001) - 1000;
            updates.add(l, r, delta);
            for (auto i = l; i < r; ++i) direct[i] += delta;
            assert(updates.materialize() == direct);
            PrefixSum p(direct);
            assert(p.prefix_sum(r) == std::accumulate(direct.begin(), direct.begin() + r, 0LL));
            assert(p.sum(l, r) == std::accumulate(direct.begin() + l, direct.begin() + r, 0LL));
        }
    }

    for (int h = 0; h <= 11; ++h) for (int w = 0; w <= 12; ++w) {
        DifferenceArray2D<ll> updates(h, w);
        assert(updates.height() == unsigned(h) && updates.width() == unsigned(w));
        std::vector direct(h, std::vector<ll>(w));
        for (int t = 0; t < 120; ++t) {
            auto [y0, y1] = bounds(h);
            auto [x0, x1] = bounds(w);
            ll delta = int(gen() % 2001) - 1000;
            updates.add(y0, x0, y1, x1, delta);
            for (auto i = y0; i < y1; ++i)
                for (auto j = x0; j < x1; ++j) direct[i][j] += delta;
            assert(updates.materialize() == direct);
            PrefixSum2D p(direct);
            assert(p.height() == unsigned(h) && p.width() == unsigned(h ? w : 0));
            auto oracle = [&](unsigned a, unsigned b, unsigned c, unsigned d) {
                ll sum = 0;
                for (auto i = a; i < c; ++i) for (auto j = b; j < d; ++j) sum += direct[i][j];
                return sum;
            };
            for (int k = 0; k < 12; ++k) {
                auto [a, c] = bounds(h);
                auto [b, d] = bounds(h ? w : 0);
                assert(p.sum(a, b, c, d) == oracle(a, b, c, d));
                assert(p.prefix_sum(c, d) == oracle(0, 0, c, d));
            }
        }
    }
}
