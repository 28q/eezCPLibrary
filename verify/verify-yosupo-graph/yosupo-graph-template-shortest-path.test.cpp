#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"
#include "../../daily/graph/GraphAlgorithms.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int n, m, s, t;
    if (!(std::cin >> n >> m >> s >> t)) return 0;
    auto g = eez::daily::DirectedGraph<>::read(std::cin, n, m, true, 0);
    auto r = eez::daily::dijkstra(g, s);
    if (!r.dist[t]) { std::cout << "-1\n"; return 0; }
    auto path = r.path(t);
    std::cout << *r.dist[t] << ' ' << path.size() - 1 << '\n';
    for (std::size_t i = 1; i < path.size(); ++i) std::cout << path[i-1] << ' ' << path[i] << '\n';
}
