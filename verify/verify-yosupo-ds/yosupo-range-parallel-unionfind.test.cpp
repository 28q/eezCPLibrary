#define PROBLEM "https://judge.yosupo.jp/problem/range_parallel_unionfind"

#include "../../daily/data-structure/range_parallel_union.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    using eez::daily::ntt998::mint;
    std::vector<mint> sum(n);
    for (auto& w : sum) {
        int x;
        std::cin >> x;
        w = x;
    }
    eez::daily::RangeParallelUnion uf(n);
    mint ans = 0;
    while (q--) {
        int k, a, b;
        std::cin >> k >> a >> b;
        uf.merge(a, b, k, [&](int x, int y) {
            ans += sum[x] * sum[y];
            sum[x] += sum[y];
        });
        std::cout << ans.val() << '\n';
    }
}
