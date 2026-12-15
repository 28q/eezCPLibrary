#include "../daily/graph/SteinerIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

using eez::daily::SteinerIndex;
using Arc = SteinerIndex::Arc;
using Cost = SteinerIndex::Cost;
using Mask = SteinerIndex::Mask;

static unsigned reach(unsigned root, const std::vector<Arc>& e, unsigned chosen) {
    unsigned visited = 1U << root, old;
    do {
        old = visited;
        for (unsigned i = 0; i < e.size(); ++i)
            if ((chosen & (1U << i)) && (visited & (1U << e[i].from))) visited |= 1U << e[i].to;
    } while (visited != old);
    return visited;
}

static std::size_t queries, witnesses;
static void verify(int n, const std::vector<Arc>& edges, const std::vector<int>& terminals) {
    const SteinerIndex index(n, edges, terminals);
    const Mask count = Mask(1) << terminals.size();
    assert(index.full_mask() + 1 == count);
    std::vector<std::optional<Cost>> brute(count * n);
    for (unsigned e = 0; e < (1U << edges.size()); ++e) {
        Cost cost = 0;
        for (unsigned i = 0; i < edges.size(); ++i) if (e & (1U << i)) cost += edges[i].weight;
        for (int root = 0; root < n; ++root) {
            const auto visited = reach(root, edges, e);
            Mask t = 0;
            for (std::size_t i = 0; i < terminals.size(); ++i)
                if (visited & (1U << terminals[i])) t |= Mask(1) << i;
            for (Mask p = t;; p = (p - 1) & t) {
                auto& slot = brute[p * n + root];
                if (!slot || cost < *slot) slot = cost;
                if (!p) break;
            }
        }
    }
    for (int root = 0; root < n; ++root)
        for (Mask t = 0; t < count; ++t) {
            ++queries;
            const auto expected = brute[t * n + root];
            assert(index.cost(root, t) == expected);
            const auto tree = index.tree(root, t);
            assert(tree.has_value() == expected.has_value());
            if (!tree) continue;
            ++witnesses;
            unsigned chosen = 0, seen = 1U << root;
            Cost cost = 0;
            for (auto i : tree->edges) {
                assert(i < edges.size() && !(chosen & (1U << i)));
                const auto e = edges[i];
                assert(seen & (1U << e.from));
                assert(!(seen & (1U << e.to)));
                seen |= 1U << e.to;
                chosen |= 1U << i;
                cost += e.weight;
            }
            assert(cost == *expected && cost == tree->cost);
            for (std::size_t i = 0; i < terminals.size(); ++i)
                if (t & (Mask(1) << i)) assert(seen & (1U << terminals[i]));
        }
}

int main() {
    constexpr auto M = std::numeric_limits<std::uint64_t>::max();
    verify(0, {}, {});
    verify(2, {{0, 1, 0}, {1, 0, 0}, {0, 0, 0}}, {0, 1});
    verify(4, {{0, 1, M}, {1, 2, M}, {1, 3, M}, {0, 1, M-1}}, {3, 2, 1});
    std::mt19937_64 rng(1894838);
    for (int i = 0; i < 2000; ++i) {
        const int n = 1 + rng() % 6, m = rng() % 11;
        std::vector<int> t(n);
        std::iota(t.begin(), t.end(), 0);
        std::shuffle(t.begin(), t.end(), rng);
        t.resize(rng() % (std::min(n, 4) + 1));
        std::vector<Arc> edges;
        for (int j = 0; j < m; ++j) {
            const int u = rng() % n, v = rng() % n;
            edges.push_back({u, v, i % 13 == 0 ? M - rng() % 5 : rng() % 4});
        }
        verify(n, edges, t);
    }
    const std::vector<int> multiple{0, 0};
    bool bad = false;
    try { (void)SteinerIndex(2, {}, multiple); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)SteinerIndex(2, {}, std::vector<int>{0, 1}, 7); }
    catch (const std::length_error&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)SteinerIndex(2, std::vector<Arc>{{0, 2, 1}}, {}); }
    catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)SteinerIndex(65, {}, std::vector<int>(65)); }
    catch (const std::length_error&) { bad = true; }
    assert(bad);
    const SteinerIndex edge(2, std::vector<Arc>{{0, 1, M}}, std::vector<int>{1}, 4);
    assert(edge.cost(0, 1) == M && !edge.tree(0, 0)->edges.size());
    bad = false;
    try { (void)edge.tree(0, 2); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    std::cout << queries << " exhaustive costs, " << witnesses << " checked witnesses\n";
}
