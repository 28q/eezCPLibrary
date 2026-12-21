#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MinSumOfSegmentMaxima.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/MinSumOfSegmentMaxima.hpp.html
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct SegmentMaximaPartition {
    std::int64_t cost;
    std::vector<std::size_t> cuts;
};

inline std::optional<SegmentMaximaPartition> min_sum_of_segment_maxima(
    std::span<const std::int64_t> a,std::size_t groups,
    std::size_t min_length=1,std::size_t max_length=std::numeric_limits<std::size_t>::max()) {
    using I=std::int64_t;
    const auto n=a.size();
    if (!min_length || min_length>max_length) throw std::invalid_argument("segment maxima length bounds");
    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))
        throw std::length_error("segment maxima length");
    for (auto x:a) if (x<-1'000'000'000 || x>1'000'000'000)
        throw std::out_of_range("segment maxima value");
    if (!groups) return n?std::nullopt:std::optional<SegmentMaximaPartition>{{0,{0}}};
    if (groups>n/min_length || groups<n/max_length+std::size_t(n%max_length!=0))
        return std::nullopt;

    using Best=std::optional<std::pair<I,std::size_t>>;
    const auto op=[](const Best& x,const Best& y) -> Best {
        if (!x) return y;
        if (!y) return x;
        return std::min(*x,*y);
    };
    const auto map=[](I x,Best y) {
        if (y) y->first+=x;
        return y;
    };
    const auto compose=[](I x,I y){return x+y;};
    std::vector<std::optional<I>> old(n+1),next(n+1);
    std::vector<std::vector<std::size_t>> prev(groups,std::vector<std::size_t>(n+1,n));
    old[0]=0;
    for (std::size_t t=0;t<groups;++t) {
        LazySegmentTree<Best,I,decltype(op),decltype(map),decltype(compose)> tree(
            n, std::nullopt,op,map,compose);
        std::vector<std::pair<I,std::size_t>> stack;
        for (std::size_t i=0;i<n;++i) {
            const auto x=a[i];
            auto l=i;
            while (!stack.empty() && stack.back().first<=x) {
                const auto [y,j]=stack.back();
                stack.pop_back();
                tree.apply(j,l,x-y);
                l=j;
            }
            stack.emplace_back(x,l);
            if (old[i]) tree.set(i,std::pair{*old[i]+x,i});
            next[i+1]=std::nullopt;
            const auto r=i+1;
            if (r<min_length) continue;
            auto best=tree.fold(r>max_length?r-max_length:0,r-min_length+1);
            if (best) {next[r]=best->first;prev[t][r]=best->second;}
        }
        old.swap(next);
        next[0]=std::nullopt;
    }
    if (!old[n]) return std::nullopt;
    SegmentMaximaPartition result{*old[n],{n}};
    for (auto t=groups,r=n;t--;) {
        r=prev[t][r];
        result.cuts.push_back(r);
    }
    std::reverse(result.cuts.begin(),result.cuts.end());
    return result;
}

} // namespace eez::daily
