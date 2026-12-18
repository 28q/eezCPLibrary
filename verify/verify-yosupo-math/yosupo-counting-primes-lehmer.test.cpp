#define PROBLEM "https://judge.yosupo.jp/problem/counting_primes"
#include "../../daily/math/LehmerPrimeCounter.hpp"
#include <cstdint>
#include <iostream>

int main() {
    std::uint64_t n;
    if (!(std::cin>>n)) return 0;
    eez::daily::LehmerPrimeCounter counter(n);
    std::cout<<counter.count(n)<<'\n';
}
