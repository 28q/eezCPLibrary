#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_primes"
#include "../../daily/math/SegmentedPrimeSieve.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::uint32_t n,a,b;
    if (!(std::cin >> n >> a >> b)) return 0;
    const eez::daily::SegmentedPrimeSieve sieve(22360);
    const auto mask=sieve.flags(0,n);
    std::uint32_t count=0, next=b;
    std::vector<std::uint32_t> pick;
    for (std::uint32_t i=2;i<=n;++i) if (mask[i]) {
        if (count==next) { pick.push_back(i);next+=a; }
        ++count;
    }
    std::cout<<count<<' '<<pick.size()<<'\n';
    for(std::size_t i=0;i<pick.size();++i) std::cout<<pick[i]<<(i+1==pick.size()?'\n':' ');
    if (pick.empty()) std::cout << '\n';
}
