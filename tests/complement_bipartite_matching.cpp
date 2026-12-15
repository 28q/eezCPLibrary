#include "../daily/graph/complement_bipartite_matching.hpp"
#include <cassert>
#include <random>

using eez::daily::complement_bipartite_matching;
using Pairs = std::vector<std::pair<int, int>>;

void check(int l, int r, const Pairs& forbidden) {
    std::vector<std::vector<bool>> allowed(l, std::vector<bool>(r, true));
    for (auto [u, v] : forbidden) allowed[u][v] = false;
    // Explicit allowed graph, reference augmenting one path at a time.
    std::vector<int> mate(r, -1);
    int max_size = 0;
    for (int u = 0; u < l; ++u) {
        std::vector<bool> seen(r);
        auto dfs = [&](auto&& self, int x) -> bool {
            for (int y = 0; y < r; ++y) if (allowed[x][y] && !seen[y]) {
                seen[y] = true;
                if (mate[y] < 0 || self(self, mate[y])) {
                    mate[y] = x;
                    return true;
                }
            }
            return false;
        };
        max_size += dfs(dfs, u);
    }

    const auto got = complement_bipartite_matching(l, r, forbidden);
    assert(got.size == max_size);
    assert(got.left.size() == static_cast<std::size_t>(l));
    assert(got.right.size() == static_cast<std::size_t>(r));
    int pairs = 0;
    for (int u = 0; u < l; ++u) if (got.left[u] != -1) {
        const int v = got.left[u];
        assert(v >= 0 && v < r && got.right[v] == u && allowed[u][v]);
        ++pairs;
    }
    for (int v = 0; v < r; ++v) if (got.right[v] != -1) {
        const int u = got.right[v];
        assert(u >= 0 && u < l && got.left[u] == v);
    }
    assert(pairs == max_size);
}

int main() {
    check(0, 7, {});
    check(6, 0, {});
    check(0, 0, {});
    for (int l = 0; l <= 4; ++l) for (int r = 0; r <= 4; ++r) {
        for (int mask = 0; mask < (1 << (l*r)); ++mask) {
            Pairs forbidden;
            for (int u = 0; u < l; ++u) for (int v = 0; v < r; ++v)
                if ((mask >> (u*r+v)) & 1) forbidden.emplace_back(u, v);
            check(l, r, forbidden);
        }
    }

    std::mt19937 rng(314159);
    for (int t = 0; t < 4000; ++t) {
        const int l = 1 + rng() % 29, r = 1 + rng() % 31, density = rng() % 101;
        Pairs forbidden;
        for (int u = 0; u < l; ++u) for (int v = 0; v < r; ++v) if (int(rng() % 100) < density) {
            forbidden.emplace_back(u, v);
            if (rng() % 3 == 0) forbidden.emplace_back(u, v);
        }
        std::shuffle(forbidden.begin(), forbidden.end(), rng);
        check(l, r, forbidden);
    }

    // Phase 1 matches u to v=u for u<n-1, leaving the last left/right
    // unmatched. The next phase's only augmenting path has n left vertices.
    {
        constexpr int n = 1200;
        Pairs forbidden;
        for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v) {
            const bool allowed = u == n-1 ? v == 0 : (v == u || v == u+1);
            if (!allowed) forbidden.emplace_back(u, v);
        }
        const auto m = complement_bipartite_matching(n, n, forbidden);
        assert(m.size == n && m.left.back() == 0);
        for (int u = 0; u < n-1; ++u) assert(m.left[u] == u+1);
    }
    const auto dense = complement_bipartite_matching(100000, 101000, {{0, 0}, {99999, 100001}});
    assert(dense.size == 100000 && dense.left.front() != 0);

    try { complement_bipartite_matching(-1, 0, {}); assert(false); }
    catch (const std::invalid_argument&) {}
    try { complement_bipartite_matching(0, 2, {{0, 0}}); assert(false); }
    catch (const std::out_of_range&) {}
}
