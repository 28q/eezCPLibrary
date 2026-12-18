// Local sample verifier for https://atcoder.jp/contests/dp/tasks/dp_m
#include "../../daily/math/BoundedCompositionCounts.hpp"
#include "../../daily/math/ModInt.hpp"
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,s;
    if(!(std::cin>>n>>s)) return 0;
    std::vector<std::pair<std::size_t,std::size_t>> bounds(n);
    for(auto& x:bounds) std::cin>>x.second;
    using F=eez::daily::ModInt<1000000007>;
    std::cout<<eez::daily::bounded_composition_counts<F>(bounds,s)[s]<<'\n';
}
