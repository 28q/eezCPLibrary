#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumThreshold.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumThreshold.hpp.html
#include "detail/SignedPrefixSum.hpp"
#include <cstddef>
#include <cstdint>
#include <deque>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {

enum class SumThreshold { at_least,at_most };
struct SubarrayThresholdWitness {
    std::size_t l,r;
    bool operator==(const SubarrayThresholdWitness&) const=default;
};
struct SubarrayThresholdExtrema {
    std::optional<SubarrayThresholdWitness> shortest,longest;
};

// Nonempty intervals satisfying the inclusive bound. A tie in length
// goes to the earliest interval. Only prefix sums must fit int64_t.
inline SubarrayThresholdExtrema subarray_sum_threshold(
    std::span<const std::int64_t> a,std::int64_t k,SumThreshold bound=SumThreshold::at_least) {
    const auto p=signed_prefix_detail::prefix(a);
    const bool lower=bound==SumThreshold::at_least;
    auto good=[&](std::size_t l,std::size_t r) {
        return lower?!signed_prefix_detail::difference_less(p[r],p[l],k)
                    :!signed_prefix_detail::difference_greater(p[r],p[l],k);
    };
    auto better=[&](auto x,auto y) { return lower?p[x]<p[y]:p[x]>p[y]; };
    SubarrayThresholdExtrema result;
    {
        std::deque<std::size_t> candidates;
        for (std::size_t r=0;r<p.size();++r) {
            while (!candidates.empty() && good(candidates.front(),r)) {
                const auto l=candidates.front();
                candidates.pop_front();
                const auto old=result.shortest;
                if (!old || r-l<old->r-old->l || (r-l==old->r-old->l && l<old->l))
                    result.shortest=SubarrayThresholdWitness{l,r};
            }
            while (!candidates.empty() && !better(candidates.back(),r)) candidates.pop_back();
            candidates.push_back(r);
        }
    }
    std::vector<std::size_t> records;
    for (std::size_t i=0;i+1<p.size();++i)
        if (records.empty() || better(i,records.back())) records.push_back(i);
    for (std::size_t r=p.size();--r;) {
        while (!records.empty() && records.back()>=r) records.pop_back();
        while (!records.empty() && good(records.back(),r)) {
            const auto l=records.back();
            records.pop_back();
            const auto old=result.longest;
            if (!old || r-l>old->r-old->l || (r-l==old->r-old->l && l<old->l))
                result.longest=SubarrayThresholdWitness{l,r};
        }
    }
    return result;
}

} // namespace eez::daily
