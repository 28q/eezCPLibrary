#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_totient_function"
#include "../../daily/math/CoprimeRectangleCounter.hpp"
#include "../../daily/math/ModInt.hpp"
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::uint64_t n;
    if(!(std::cin>>n)) return 0;
    using F=eez::daily::ModInt<998244353>;
    eez::daily::CoprimeRectangleCounter<F> counter(2000000);
    std::cout<<(counter.count_leq(n,n)+F(n!=0))/F(2)<<'\n';
}
