// Local sample verifier for https://atcoder.jp/contests/typical90/tasks/typical90_s
#include "../../daily/dp/WeightedNoncrossingMatching.hpp"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if(!(std::cin>>n)) return 0;
    std::vector<long long> a(2*n);
    for(auto& x:a) std::cin>>x;
    const auto ans=eez::daily::weighted_noncrossing_matching<long long>(2*n,[&](auto i,auto j) {
        return std::optional<long long>(std::llabs(a[i]-a[j]));
    },true);
    std::cout<<ans->cost<<'\n';
}
