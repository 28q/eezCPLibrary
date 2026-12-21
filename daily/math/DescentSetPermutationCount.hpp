#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/DescentSetPermutationCount.hpp
// https://28q.github.io/eezCPLibrary/daily/math/DescentSetPermutationCount.hpp.html
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// Descent i means permutation[i-1] > permutation[i], 1 <= i < n.
template<class T,class Choose>
T descent_set_permutation_count(std::size_t n,std::span<const std::size_t> descents,Choose choose) {
    if(!n && descents.empty()) return T{1};
    std::vector<std::size_t> ends{0};
    for(const auto i:descents) {
        if(i<=ends.back() || i>=n) throw std::invalid_argument("invalid descent set");
        ends.push_back(i);
    }
    ends.push_back(n);
    std::vector<T> exact(ends.size(),T{0});
    exact[0]=T{1};
    for(std::size_t j=1;j<ends.size();++j) {
        for(std::size_t i=0;i<j;++i) {
            const auto term=exact[i]*choose(ends[j],ends[i]);
            if((j-i)&1) exact[j]=exact[j]+term;
            else exact[j]=exact[j]-term;
        }
    }
    return exact.back();
}

template<class T>
T descent_set_permutation_count(std::size_t n,std::span<const std::size_t> descents) {
    if(n==std::numeric_limits<std::size_t>::max()) throw std::length_error("Pascal row too large");
    if(descents.empty()) return T{1};
    std::vector<T> row(n+1,T{0});
    row[0]=T{1};
    std::size_t last=0;
    return descent_set_permutation_count<T>(n,descents,[&](std::size_t a,std::size_t b) {
        while(last<a) {
            ++last;
            for(auto j=last;j>0;--j) row[j]=row[j]+row[j-1];
        }
        return row[b];
    });
}
}  // namespace eez::daily
