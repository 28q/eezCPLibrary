#define PROBLEM "https://judge.yosupo.jp/problem/persistent_unionfind"
#include "../../daily/data-structure/PersistentUnionFind.hpp"
#include <iostream>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    eez::daily::PersistentUnionFind dsu(n);
    std::vector<std::size_t> version(q + 1);
    for (int i = 0; i < q; ++i) {
        int t, k, u, v;
        std::cin >> t >> k >> u >> v;
        if (!t) version[i + 1] = dsu.unite(version[k + 1], u, v);
        else std::cout << int(dsu.same(version[k + 1], u, v)) << '\n';
    }
}
