#include "../daily/data-structure/DynamicAntichain.hpp"

#include <cassert>
#include <climits>
#include <numeric>
#include <random>

using eez::daily::DynamicMaximumWeightAntichain;

static bool ancestor(const std::vector<int>& p, int a, int b) {
    for (; b != -1; b = p[b]) if (a == b) return true;
    return a == -1;
}
static long long exhaustive(const std::vector<int>& p,
    const std::vector<long long>& w, int root) {
    long long best = 0;
    for (unsigned mask = 1; mask < (1u << p.size()); ++mask) {
        bool good = true;
        long long sum = 0;
        for (int v = 0; v < int(p.size()); ++v) if ((mask >> v) & 1u) {
            good &= ancestor(p, root, v);
            for (int u = p[v]; u != -1; u = p[u])
                good &= !((mask >> u) & 1u);
            sum += w[v];
        }
        if (good) best = std::max(best, sum);
    }
    return best;
}
// Recompute from scratch by recursive traversal on the small oracle forests.
static long long rec(const std::vector<int>& p,
    const std::vector<long long>& w, int root) {
    long long sum = 0;
    for (int v = 0; v < int(p.size()); ++v)
        if (p[v] == root) sum += rec(p, w, v);
    return root == -1 ? sum : std::max(w[root], sum);
}
int main() {
    std::mt19937 rng(371984);
    for (int n : {0, 1, 2, 5, 8, 17, 84, 229}) {
        for (int t = 0; t < 28; ++t) {
            std::vector<int> order(n), p(n);
            std::iota(order.begin(), order.end(), 0);
            std::shuffle(order.begin(), order.end(), rng);
            for (int i = 0; i < n; ++i) {
                int k = int(rng() % (i + 1));
                p[order[i]] = k == i ? -1 : order[k];
            }
            std::vector<long long> w(n);
            DynamicMaximumWeightAntichain d(p, w);
            for (int q = 0; q < 90; ++q) {
                if (n) {
                    int v = int(rng() % n);
                    d.set_weight(v, w[v] = int(rng() % 201) - 100);
                }
                auto expected = [&](int v) {
                    return n <= 8 ? exhaustive(p, w, v) : rec(p, w, v);
                };
                assert(d.best_all() == expected(-1));
                for (int i = 0; i < std::min(3, n); ++i) {
                    int v = int(rng() % n);
                    assert(d.best_subtree(v) == expected(v));
                }
            }
        }
    }
    DynamicMaximumWeightAntichain bounds({-1, 0, 0, 2, 2},
                                          {0, 0, 0, 0, LLONG_MAX});
    assert(bounds.best_all() == LLONG_MAX);
    bounds.set_weight(4, LLONG_MIN);
    assert(bounds.best_all() == 0);
    bounds.set_weight(3, LLONG_MAX);
    assert(bounds.best_all() == LLONG_MAX);
    for (const std::vector<int>& p : {std::vector<int>{1, 0}, {0}, {3}, {-2}}) {
        bool rejected = false;
        try {
            DynamicMaximumWeightAntichain d(p, std::vector<long long>(p.size()));
        } catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    }
    std::vector<int> path(100000);
    std::iota(path.begin(), path.end(), -1);
    DynamicMaximumWeightAntichain deep(path, std::vector<long long>(path.size(), -5));
    deep.set_weight(99999, 7);
    deep.set_weight(42, 18);
    assert(deep.best_all() == 18 && deep.best_subtree(43) == 7);
}
