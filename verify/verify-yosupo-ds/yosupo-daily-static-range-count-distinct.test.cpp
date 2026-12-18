#define PROBLEM "https://judge.yosupo.jp/problem/static_range_count_distinct"
#include "../../daily/data-structure/OfflineDistinctCount.hpp"
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> a(n);
    for (auto& v : a) std::cin >> v;
    std::vector<std::pair<std::size_t, std::size_t>> queries(q);
    for (auto& [l, r] : queries) std::cin >> l >> r;
    for (auto x : eez::daily::offline_distinct_count(a, queries)) std::cout << x << '\n';
}
