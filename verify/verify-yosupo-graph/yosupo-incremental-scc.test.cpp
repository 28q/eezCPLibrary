#define PROBLEM "https://judge.yosupo.jp/problem/incremental_scc"

#include "../../daily/graph/incremental_scc_events.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    using eez::daily::ntt998::mint;
    std::vector<mint> sum(n);
    for (auto& v : sum) {
        int x;
        std::cin >> x;
        v = x;
    }
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::cin >> u >> v;
    const auto events = eez::daily::incremental_scc_events(n, edges);
    std::vector<int> p(n, -1);
    auto leader = [&](int v) {
        while (p[v] >= 0) {
            if (p[p[v]] >= 0) p[v] = p[p[v]];
            else v = p[v];
        }
        return v;
    };
    mint ans = 0;
    std::size_t i = 0;
    for (int pfx = 1; pfx <= m; ++pfx) {
        while (i < events.size() && events[i].prefix == pfx) {
            auto [prefix, u, v] = events[i++];
            int a = leader(u), b = leader(v);
            if (p[a] > p[b]) std::swap(a, b);
            p[a] += p[b];
            p[b] = a;
            ans += sum[a] * sum[b];
            sum[a] += sum[b];
        }
        std::cout << ans.val() << '\n';
    }
}
