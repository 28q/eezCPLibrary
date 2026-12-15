// Local verifier for https://www.luogu.com.cn/problem/P2371.
#include "../daily/math/additive_semigroup.hpp"
#include <iostream>

int main() {
    int n;
    std::int64_t lo, hi;
    if (!(std::cin >> n >> lo >> hi)) return 0;
    std::vector<std::int64_t> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << eez::daily::AdditiveSemigroup(a).count_range(lo, hi) << '\n';
}
