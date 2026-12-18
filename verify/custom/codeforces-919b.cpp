// Local sample verifier for https://codeforces.com/problemset/problem/919/B
#include "../../daily/dp/DigitSumIndex.hpp"
#include <cstdint>
#include <iostream>
#include <limits>

int main() {
    std::uint64_t k;
    if(!(std::cin>>k)) return 0;
    const eez::daily::DigitSumIndex index(std::numeric_limits<std::uint64_t>::max(),10,10);
    std::cout<<index.kth(k-1).value()<<'\n';
}
