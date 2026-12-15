#define PROBLEM "https://judge.yosupo.jp/problem/static_range_lis_query"

#include "../../fast/dp/RangeLIS.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> p(n);
    for (int& value : p) std::cin >> value;
    const eez::fast::RangeLIS index(p);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << index.query(l,r) << '\n';
    }
}
