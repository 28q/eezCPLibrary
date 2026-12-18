#include "../daily/tree/TreeLongPathPacking.hpp"

#include <cassert>
#include <random>

using Packing = eez::daily::TreeLongPathPacking;
using Length = Packing::Length;

int main() {
    std::mt19937 rng(339106);
    for (int t = 0; t < 3500; ++t) {
        const int n = static_cast<int>(rng() % 10);
        std::vector<Packing::Edge> edges;
        for (int i = 1; i < n; ++i) if (rng() % 6 != 0)
            edges.push_back({i, static_cast<int>(rng() % i), rng() % 8});
        std::shuffle(edges.begin(), edges.end(), rng);
        Packing p(n, edges);
        std::vector<Length> lengths(1 << edges.size());
        std::vector<std::vector<int>> masks(n, std::vector<int>(n, -1));
        for (int root = 0; root < n; ++root) {
            masks[root][root] = 0;
            for (int round = 0; round < n; ++round) for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
                auto [u, v, w] = edges[i];
                if (masks[root][u] == -1) std::swap(u, v);
                if (masks[root][u] == -1 || masks[root][v] != -1) continue;
                const auto used = masks[root][u];
                masks[root][v] = used | (1 << i);
                lengths[masks[root][v]] = lengths[used] + w;
            }
        }
        std::vector<int> all;
        for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v)
            if (masks[u][v] != -1) all.push_back(masks[u][v]);
        std::vector<std::optional<Length>> best(edges.size() + 2);
        const auto check = [&](const std::vector<Packing::Path>& paths, Length threshold) {
            int used = 0;
            for (const auto [u, v, w] : paths) {
                assert(u >= 0 && u < n && v >= 0 && v < n && u != v);
                const int path = masks[u][v];
                assert(path > 0 && (used & path) == 0 && lengths[path] == w && w >= threshold);
                used |= path;
            }
        };
        Length sum = 0;
        for (const auto& e : edges) sum += e.length;
        for (Length threshold = 0; threshold <= sum + 1; ++threshold) {
            std::vector<int> dp(lengths.size(), -1);
            dp[0] = 0;
            for (int path : all) if (lengths[path] >= threshold)
                for (int used = 0; used < static_cast<int>(dp.size()); ++used)
                    if ((used & path) == 0 && dp[used] >= 0)
                        dp[used | path] = std::max(dp[used | path], dp[used] + 1);
            const int want = *std::max_element(dp.begin(), dp.end());
            for (int k = 1; k <= want; ++k) best[k] = threshold;
            const auto paths = p.pack(threshold);
            assert(static_cast<int>(paths.size()) == want && p.count(threshold) == want);
            check(paths, threshold);
        }
        for (int k = 1; k < static_cast<int>(best.size()); ++k) {
            const auto ans = p.maximize_minimum(k);
            assert(ans.has_value() == best[k].has_value());
            if (ans) {
                assert(ans->minimum_length == *best[k] && static_cast<int>(ans->paths.size()) == k);
                check(ans->paths, *best[k]);
            }
        }
    }
    const auto top = std::numeric_limits<Length>::max();
    const std::vector<Packing::Edge> wide{{0, 1, top}, {1, 2, 0}};
    assert(Packing(3, wide).maximize_minimum(1)->minimum_length == top);
    assert(Packing(3, wide).maximize_minimum(2)->minimum_length == 0);
    for (const auto& bad : std::vector<std::vector<Packing::Edge>>{
           {{0, 0, 0}}, {{0, 1, 0}, {1, 0, 0}}, {{0, 2, 0}}, {{0, 1, top}, {0, 1, 1}}}) {
        bool threw = false;
        try { (void)Packing(2, bad); }
        catch (const std::invalid_argument&) { threw = true; }
        catch (const std::overflow_error&) { threw = true; }
        assert(threw);
    }
    bool threw = false;
    try { (void)Packing(0, {}).maximize_minimum(0); }
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
    std::vector<Packing::Edge> stress;
    for (int v = 1; v < 120001; ++v) stress.push_back({v - 1, v, 1});
    assert(Packing(120001, stress).count(3) == 40000);
    for (auto& e : stress) e.u = 0;
    assert(Packing(120001, stress).count(2) == 60000);
}
