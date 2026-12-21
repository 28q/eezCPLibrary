#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LongestBudgetAlignment.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LongestBudgetAlignment.hpp.html
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace eez::daily {

struct LongestBudgetAlignment {
    std::size_t first=0,second=0,length=0;
    std::uint64_t cost=0;
};

// score(i,j) is a pure integer nonnegative comparison cost, without insertions or deletions.
template<class Score>
LongestBudgetAlignment longest_budget_alignment(
    std::size_t n,std::size_t m,std::uint64_t budget,Score&& score) {
    using Z=std::size_t;
    using U=std::uint64_t;
    using Cost=std::remove_cvref_t<decltype(score(Z{},Z{}))>;
    static_assert(std::integral<Cost> && std::numeric_limits<Cost>::digits<=64);
    LongestBudgetAlignment best;
    if (!n || !m) return best;
    auto cost=[&](Z i,Z j) {
        const Cost w=score(i,j);
        if constexpr (std::signed_integral<Cost>)
            if (w<0) throw std::invalid_argument("negative aligned position cost");
        return U(w);
    };
    auto diagonal=[&](Z a,Z b) {
        const auto len=std::min(n-a,m-b);
        U sum=0;
        for (Z l=0,r=0;r<len;++r) {
            const auto w=cost(a+r,b+r);
            if (w>budget) {sum=0;l=r+1;continue;}
            while (sum>budget-w) {
                sum-=cost(a+l,b+l);
                ++l;
            }
            sum+=w;
            const auto width=r-l+1;
            if (width>best.length || (width==best.length &&
                std::pair{a+l,b+l}<std::pair{best.first,best.second}))
                best={a+l,b+l,width,sum};
        }
    };
    for (Z a=0;a<n;++a) diagonal(a,0);
    for (Z b=1;b<m;++b) diagonal(0,b);
    return best;
}

template<class A,class B>
LongestBudgetAlignment longest_mismatch_alignment(const A& a,const B& b,std::uint64_t budget) {
    return longest_budget_alignment(a.size(),b.size(),budget,[&](std::size_t i,std::size_t j) {
        return !(a[i]==b[j]);
    });
}

} // namespace eez::daily
