#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_quotients"
#include "../../daily/math/QuotientIntervals.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::uint64_t n;
    if(!(std::cin>>n)) return 0;
    std::vector<std::uint64_t> q;
    eez::daily::for_each_quotient_interval(n,1,n,
        [&](auto row){q.push_back(row.quotient);},true);
    std::cout<<q.size()<<'\n';
    for(std::size_t i=0;i<q.size();++i) std::cout<<(i?" ":"")<<q[i];
    std::cout<<'\n';
}
