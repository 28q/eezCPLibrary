#define PROBLEM "https://judge.yosupo.jp/problem/pfaffian_of_matrix"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/linear-algebra/AlternatingForm.hpp"
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) return 0;
    n *= 2;
    using M = eez::daily::ntt998::mint;
    std::vector<M> a(n * n);
    for (auto& x : a) {
        int t;
        std::cin >> t;
        x = t;
    }
    const auto result = eez::daily::reduce_alternating_form<M>(n, a, 0, 1, [](M x) { return x.inv(); });
    std::cout << result.pfaffian.val() << '\n';
}
