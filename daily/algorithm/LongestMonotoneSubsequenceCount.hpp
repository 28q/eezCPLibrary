#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestMonotoneSubsequenceCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestMonotoneSubsequenceCount.hpp.html
#include "LongestIncreasingSubsequence.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <vector>

namespace eez::daily {

template<class Count>
struct MonotoneLengthCount {
    std::size_t length=0;
    Count count{};
    bool operator==(const MonotoneLengthCount&) const=default;
};
template<class Count>
struct MonotoneSubsequenceCounts {
    MonotoneLengthCount<Count> best;
    std::vector<MonotoneLengthCount<Count>> ending;
};

// Counts position-distinct longest subsequences, including one empty
// subsequence only when the input is empty.
template<class Count=std::uint64_t,class Seq,class Less=std::less<>>
MonotoneSubsequenceCounts<Count> count_longest_monotone_subsequences(
    const Seq& a,LisOrder order=LisOrder::strict,Less less=Less{},Count one=Count{1}) {
    using Entry=MonotoneLengthCount<Count>;
    auto merge=[](const Entry& x,const Entry& y) -> Entry {
        if (x.length!=y.length) return x.length>y.length?x:y;
        return {x.length,Count(x.count+y.count)};
    };
    const auto n=static_cast<std::size_t>(a.size());
    MonotoneSubsequenceCounts<Count> result;
    if (!n) { result.best.count=one; return result; }
    std::vector<std::size_t> indices(n),rank(n);
    std::iota(indices.begin(),indices.end(),std::size_t{});
    std::sort(indices.begin(),indices.end(),[&](auto i,auto j) { return less(a[i],a[j]); });
    std::size_t classes=1;
    for (std::size_t i=0;i<n;++i) {
        if (i && less(a[indices[i-1]],a[indices[i]])) ++classes;
        rank[indices[i]]=classes;
    }
    std::vector<Entry> bit(classes+1);
    result.ending.reserve(n);
    for (std::size_t i=0;i<n;++i) {
        auto p=rank[i];
        auto q=p-static_cast<unsigned>(order==LisOrder::strict);
        Entry best;
        for (;q;q-=q&(0-q)) best=merge(best,bit[q]);
        Entry add{best.length+1,best.length?best.count:one};
        result.ending.push_back(add);
        result.best=merge(result.best,add);
        for (;p<=classes;p+=p&(0-p)) bit[p]=merge(bit[p],add);
    }
    return result;
}

} // namespace eez::daily
