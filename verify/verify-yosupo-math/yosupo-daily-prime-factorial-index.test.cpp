#define PROBLEM "https://judge.yosupo.jp/problem/factorial"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/math/PrimeFactorialIndex.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t q;
    if(!(std::cin>>q) || !q) return 0;
    std::vector<std::uint32_t> n(q);
    for(auto& x:n) std::cin>>x;
    namespace ntt=eez::daily::ntt998;
    const eez::daily::PrimeFactorialIndex<ntt::mint> index(ntt::mod,*std::max_element(n.begin(),n.end()),ntt::convolution);
    for(const auto x:n) std::cout<<index.factorial(x).val()<<'\n';
}
