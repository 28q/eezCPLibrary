// Local sample verifier for https://codeforces.com/problemset/problem/612/E
#include "../../daily/math/PermutationKthRoot.hpp"
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if(!(std::cin>>n)) return 0;
    std::vector<std::size_t> p(n);
    for(auto& x:p) { std::cin>>x;--x; }
    const auto q=eez::daily::permutation_kth_root(p,2);
    if(!q) { std::cout<<-1<<'\n';return 0; }
    for(std::size_t i=0;i<n;++i) std::cout<<((*q)[i]+1)<<(i+1==n?'\n':' ');
}
