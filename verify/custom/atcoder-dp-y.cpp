// Local adapter for https://atcoder.jp/contests/dp/tasks/dp_y
#include "../../daily/dp/SparseObstaclePaths.hpp"
#include "../../daily/math/ModInt.hpp"
#include "../../daily/math/PrimeCombinatorics.hpp"
#include <iostream>

int main() {
    using namespace eez::daily;
    constexpr std::uint32_t mod=1000000007;
    std::uint64_t h,w,n;
    std::cin>>h>>w>>n;
    std::vector<std::pair<std::uint64_t,std::uint64_t>> blocked;
    for (std::uint64_t p=0;p<n;++p) {
        std::uint64_t r,c;
        std::cin>>r>>c;
        blocked.emplace_back(r-1,c-1);
    }
    const PrimeCombinatorics comb(mod,h+w-2);
    std::cout<<sparse_obstacle_paths<ModInt<mod>>({h-1,w-1},std::move(blocked),
        [&](auto i,auto j){return comb.choose(i,j);}).value()<<'\n';
}
