#include "../daily/graph/BipolarOrientation.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::daily;
using Edge = std::pair<int, int>;

static bool brute(int n, const std::vector<Edge>& edges, int s, int t) {
    std::vector<int> mid, rank(n);
    for (int v = 0; v < n; ++v) if (v != s && v != t) mid.push_back(v);
    rank[s] = 0; rank[t] = n-1;
    do {
        for (int i = 0; i < n-2; ++i) rank[mid[i]] = i+1;
        std::vector<bool> before(n), after(n);
        for (auto [u, v] : edges) {
            if (rank[u] > rank[v]) std::swap(u,v);
            before[v] = after[u] = true;
        }
        bool okay = n > 1;
        for (int v = 0; v < n; ++v)
            if ((v != s && !before[v]) || (v != t && !after[v])) okay = false;
        if (okay) return true;
    } while (std::next_permutation(mid.begin(), mid.end()));
    return false;
}

static void certify(int n, const std::vector<Edge>& edges, int s, int t,
                    const BipolarOrientation& a) {
    if (a.failure) {
        assert(a.rank.empty() && a.order.empty());
        const auto f = *a.failure;
        assert(f.first >= 0 && f.first < n && f.second >= 0 && f.second < n && f.first != f.second);
        std::vector<std::vector<int>> adj(n);
        const auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
        for (auto [u,v] : edges) add(u,v);
        if (f.kind == BipolarFailure::Kind::articulation) {
            assert(f.cut >= 0 && f.cut < n && f.cut != f.first && f.cut != f.second);
            add(s,t);
        } else assert(f.first == s && f.cut == -1);
        std::vector<bool> seen(n);
        std::vector<int> q{f.first};
        seen[f.first] = true;
        for (std::size_t i = 0; i < q.size(); ++i)
            for (int w : adj[q[i]])
                if (w != f.cut && !seen[w]) { seen[w] = true; q.push_back(w); }
        assert(!seen[f.second]);
        return;
    }
    assert(a.rank.size() == static_cast<std::size_t>(n) && a.order.size() == a.rank.size());
    assert(a.lower_edge.size() == a.rank.size() && a.higher_edge.size() == a.rank.size());
    assert(a.rank[s] == 0 && a.rank[t] == n-1);
    for (int v = 0; v < n; ++v) {
        assert(a.rank[v] >= 0 && a.rank[v] < n && a.order[a.rank[v]] == v);
        for (bool higher : {false, true}) {
            const auto id = higher ? a.higher_edge[v] : a.lower_edge[v];
            if (v == (higher ? t : s)) {
                assert(!id);
            } else {
                assert(id && *id < edges.size());
                const auto [u,w] = edges[*id];
                assert(u == v || w == v);
                const int target = u == v ? w : u;
                assert(higher ? a.rank[target] > a.rank[v] : a.rank[target] < a.rank[v]);
            }
        }
    }
}

int main() {
    std::size_t cases = 0, rank = 0, cut = 0, disconnect = 0;
    const auto check = [&](int n, const std::vector<Edge>& e, int s, int t) {
        const auto result = bipolar_orientation(n, e, s, t);
        assert(!result.failure == brute(n,e,s,t));
        certify(n,e,s,t,result);
        ++cases;
        if (!result.failure) ++rank;
        else if (result.failure->kind == BipolarFailure::Kind::articulation) ++cut;
        else ++disconnect;
    };
    for (int n = 2; n <= 5; ++n) {
        std::vector<Edge> all;
        for (int i = 0; i < n; ++i) for (int j = i+1; j < n; ++j) all.emplace_back(i,j);
        for (unsigned mask = 0; mask < (1U << all.size()); ++mask) {
            std::vector<Edge> e;
            for (unsigned j = 0; j < all.size(); ++j) if ((mask >> j) & 1) e.push_back(all[j]);
            for (int s = 0; s < n; ++s)
                for (int t = 0; t < n; ++t) if (t != s) check(n,e,s,t);
        }
    }
    std::mt19937 rng(419977);
    for (int i = 0; i < 4200; ++i) {
        const int n = 2 + rng() % 7;
        const int m = rng() % 27;
        std::vector<Edge> e;
        for (int j = 0; j < m; ++j) {
            const int u = rng() % n;
            int v = rng() % (n-1);
            if (v >= u) ++v;
            e.emplace_back(u,v);
        }
        const int s = rng() % n;
        int t = rng() % (n-1);
        if (t >= s) ++t;
        check(n,e,s,t);
    }
    constexpr int n = 200000;
    std::vector<Edge> e;
    for (int i = 1; i < n; ++i) e.emplace_back(i-1,i);
    {
        const auto a = bipolar_orientation(n,e,n-1,0);
        assert(!a.failure && a.rank[1] == n-2);
        certify(n,e,n-1,0,a);
    }
    {
        const auto a = bipolar_orientation(n,e,1,n-1);
        assert(a.failure && a.failure->kind == BipolarFailure::Kind::articulation);
        certify(n,e,1,n-1,a);
    }
    e.push_back({0,n-1});
    {
        const auto a = bipolar_orientation(n,e,0,n/2);
        assert(!a.failure);
        certify(n,e,0,n/2,a);
    }
    bool bad = false;
    try { (void)bipolar_orientation(2, std::vector<Edge>{{0,0}}, 0, 1); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)bipolar_orientation(2, {}, 0, 2); }
    catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    std::cout << cases << " permutation oracles: " << rank << " ranks, " << cut << " cut and "
              << disconnect << " disconnect certificates\n";
}
