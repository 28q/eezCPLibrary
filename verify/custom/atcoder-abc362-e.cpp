// Local sample verifier for https://atcoder.jp/contests/abc362/tasks/abc362_e
#include "../../daily/dp/ArithmeticSubsequenceCounts.hpp"
#include "../../daily/math/ModInt.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if(!(std::cin>>n)) return 0;
    std::vector<std::int64_t> a(n);
    for(auto& x:a) std::cin>>x;
    using F=eez::daily::ModInt<998244353>;
    const auto ans=eez::daily::arithmetic_subsequence_counts<F>(a);
    for(std::size_t i=1;i<=n;++i) std::cout<<ans[i]<<(i==n?'\n':' ');
}
