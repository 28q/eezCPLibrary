#define PROBLEM "https://judge.yosupo.jp/problem/kth_root_integer"
#include "../../daily/math/IntegerKthRoot.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        std::uint64_t a;
        unsigned k;
        std::cin >> a >> k;
        std::cout << eez::daily::integer_kth_root(a, k) << '\n';
    }
}
