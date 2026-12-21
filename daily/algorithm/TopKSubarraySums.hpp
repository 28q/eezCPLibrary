#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopKSubarraySums.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TopKSubarraySums.hpp.html
#include "detail/SignedPrefixSum.hpp"
#include "../data-structure/RangeExtremumIndex.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct SubarraySumWitness {
    std::int64_t sum;
    int l,r;
    bool operator==(const SubarraySumWitness&) const=default;
};

// Descending sum, ascending (l,r) on ties, nonempty intervals only.
inline std::vector<SubarraySumWitness> top_k_subarray_sums(
    std::span<const std::int64_t> a,std::size_t k,
    int min_length=1,int max_length=std::numeric_limits<int>::max()) {
    if (min_length<=0 || max_length<min_length) throw std::invalid_argument("subarray length bounds");
    if (a.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("array too large");
    const int n=static_cast<int>(a.size());
    if (n<min_length || !k) return {};
    const RangeExtremumIndex<std::int64_t,std::greater<std::int64_t>> rmq(signed_prefix_detail::prefix(a));
    const auto prefix=rmq.values();
    struct Candidate { SubarraySumWitness best; int lo,hi; };
    auto pick=[&](int l,int lo,int hi) {
        const int r=*rmq.arg_extremum(lo,hi);
        return Candidate{SubarraySumWitness{signed_prefix_detail::checked_difference(prefix[r],prefix[l]),l,r},lo,hi};
    };
    auto later=[](const Candidate& a,const Candidate& b) {
        if (a.best.sum!=b.best.sum) return a.best.sum<b.best.sum;
        if (a.best.l!=b.best.l) return a.best.l>b.best.l;
        return a.best.r>b.best.r;
    };
    std::vector<Candidate> heap;
    heap.reserve(n-min_length+1);
    for (int l=0;l<=n-min_length;++l)
        heap.push_back(pick(l,l+min_length,l+std::min(n-l,max_length)+1));
    std::make_heap(heap.begin(),heap.end(),later);
    auto push=[&](int l,int lo,int hi) {
        if (lo>=hi) return;
        heap.push_back(pick(l,lo,hi));
        std::push_heap(heap.begin(),heap.end(),later);
    };
    std::vector<SubarraySumWitness> result;
    while (result.size()<k && !heap.empty()) {
        std::pop_heap(heap.begin(),heap.end(),later);
        const auto [best,lo,hi]=heap.back();
        heap.pop_back();
        result.push_back(best);
        if (result.size()==k) break;
        push(best.l,lo,best.r);
        push(best.l,best.r+1,hi);
    }
    return result;
}

} // namespace eez::daily
