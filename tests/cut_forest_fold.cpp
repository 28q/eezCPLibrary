#include "../daily/tree/cut_forest_fold.hpp"
#include <cassert>
#include <functional>
#include <numeric>
#include <random>
#include <string>

using eez::daily::CutForestFold;
using Edges = std::vector<std::pair<int, int>>;
const auto concat = [](const std::string& a, const std::string& b) { return a + b; };

void check(
    const Edges& edges, int root, std::mt19937& rng, int rounds
) {
    const int n = edges.size() + 1;
    std::vector<std::string> val(n);
    for (int i = 0; i < n; ++i) val[i] = std::to_string(i) + ";";
    CutForestFold fold(edges, val, std::string(), concat, root);

    std::vector<std::vector<std::pair<int, int>>> adj(n);
    for (int i = 0; i < n - 1; ++i) {
        auto [a, b] = edges[i];
        adj[a].emplace_back(b, i);
        adj[b].emplace_back(a, i);
    }
    std::vector<int> preorder;
    auto dfs = [&](auto&& self, int v, int parent) -> void {
        preorder.push_back(v);
        for (auto [u, id] : adj[v]) if (u != parent) self(self, u, v);
    };
    dfs(dfs, root, -1);
    for (int q = 0; q < rounds; ++q) {
        const int p = rng() % n;
        val[p] = (q % 4 ? std::string("(") + std::to_string(p) + "," + std::to_string(q) + ")" : "");
        fold.set(p, val[p]);
        std::vector<int> cuts;
        if (q == 1) {
            cuts.resize(n - 1);
            std::iota(cuts.begin(), cuts.end(), 0);
        } else if (q > 1 && n > 1) {
            for (int i = rng() % (n * 2); i > 0; --i) cuts.push_back(rng() % (n - 1));
        }
        std::shuffle(cuts.begin(), cuts.end(), rng);
        std::vector<bool> removed(edges.size());
        for (int id : cuts) removed[id] = true;
        std::vector<int> belong(n, -1);
        std::vector<std::pair<int, std::string>> want;
        for (int v : preorder) {
            if (belong[v] < 0) {
                const int group = want.size();
                want.emplace_back(v, "");
                std::vector<int> queue{v};
                belong[v] = group;
                for (std::size_t i = 0; i < queue.size(); ++i)
                    for (auto [u, id] : adj[queue[i]]) if (!removed[id] && belong[u] == -1) {
                        belong[u] = group;
                        queue.push_back(u);
                    }
            }
            want[belong[v]].second += val[v];
        }
        assert(fold.fold_components(cuts) == want);
        std::string all;
        for (int v : preorder) all += val[v];
        const auto uncut = fold.fold_components({});
        assert(uncut.size() == 1 && uncut[0].first == root && uncut[0].second == all);
    }
}

int main() {
    std::mt19937 rng(2284);
    check({}, 0, rng, 20);
    for (int t = 0; t < 1000; ++t) {
        const int n = 1 + rng() % 36;
        Edges edges;
        for (int v = 1; v < n; ++v) {
            int p = rng() % v;
            if (t % 4 == 0) p = v - 1;
            if (t % 4 == 1) p = 0;
            if (rng() % 2) edges.emplace_back(p, v);
            else edges.emplace_back(v, p);
        }
        std::shuffle(edges.begin(), edges.end(), rng);
        check(edges, rng() % n, rng, 40);
    }

    const int n = 150000;
    Edges chain;
    for (int i = 1; i < n; ++i) chain.emplace_back(i - 1, i);
    CutForestFold large(chain, std::vector<int>(n, 1), 0, std::plus<int>());
    large.set(n / 2, 4);
    const auto two = large.fold_components({n / 2 - 1, n / 2 - 1});
    assert(two.size() == 2 && two[0].second == n / 2 && two[1].second == n / 2 + 3);

    auto rejects = [](auto f) {
        try { f(); } catch (const std::logic_error&) { return; }
        assert(false);
    };
    rejects([] { CutForestFold f(Edges{}, std::vector<int>{}, 0, std::plus<int>()); });
    rejects([] { CutForestFold f(Edges{}, std::vector<int>(2), 0, std::plus<int>()); });
    rejects([] { CutForestFold f(Edges{{0, 1}, {0, 1}}, std::vector<int>(3), 0, std::plus<int>()); });
    rejects([] { CutForestFold f(Edges{{1, 2}, {1, 2}}, std::vector<int>(3), 0, std::plus<int>()); });
    rejects([] { CutForestFold f(Edges{{0, 2}}, std::vector<int>(2), 0, std::plus<int>()); });
    rejects([] { CutForestFold f(Edges{}, std::vector<int>(1), 0, std::plus<int>(), 1); });
    rejects([&] { large.set(-1, 0); });
    rejects([&] { large.fold_components({n - 1}); });
}
