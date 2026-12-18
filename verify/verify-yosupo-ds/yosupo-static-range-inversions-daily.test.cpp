#define PROBLEM "https://judge.yosupo.jp/problem/static_range_inversions_query"
#include "../../daily/algorithm/OfflineRangeInversions.hpp"
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> a(n);
    std::vector<std::pair<int, int>> queries(q);
    for (auto& x : a) std::cin >> x;
    for (auto& [l, r] : queries) std::cin >> l >> r;
    for (auto x : eez::daily::offline_range_inversions<int>(a, queries)) std::cout << x << '\n';
}
