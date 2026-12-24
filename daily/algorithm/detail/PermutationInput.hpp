// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/PermutationInput.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/PermutationInput.hpp
#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>
namespace eez::daily::arrangement {
using Interval = std::pair<int,int>; // [first, second); Swap below uses two indices instead.
using Swap = std::pair<int,int>;
namespace detail {
inline int size(std::size_t n) {
    if(n > 100000000) throw std::length_error("arrangement: N exceeds 100000000");
    return static_cast<int>(n);
}
inline void permutation(const std::vector<int>& p) {
    const int n=size(p.size());
    std::vector<unsigned char> seen(n);
    for(int x:p) {
        if(x<0||x>=n||seen[x]) throw std::invalid_argument("not a permutation of [0,N)");
        seen[x]=1;
    }
}
} // namespace detail
} // namespace eez::daily::arrangement
