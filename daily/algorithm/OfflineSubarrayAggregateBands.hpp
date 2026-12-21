#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineSubarrayAggregateBands.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayAggregateBands.hpp.html
#include "SubarrayFoldRuns.hpp"
#include "../data-structure/FenwickTree.hpp"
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

template<class T>
struct SubarrayAggregateBand {
    std::size_t min_length,max_length;
    T low,high;  // inclusive, in Less order
};

template<class T,class Op,class Less = std::less<>,class Equal = std::equal_to<>>
std::vector<std::uint64_t> offline_subarray_aggregate_bands(
    std::span<const T> values,Op op,std::span<const SubarrayAggregateBand<T>> queries,
    Less less = {},Equal equal = {}) {
    using Count = std::uint64_t;
    const auto n = values.size();
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("subarray aggregate bands size");
    struct Event { std::size_t i; bool inclusive; };
    std::vector<Count> answer(queries.size());
    std::vector<Event> events;
    std::size_t min_len = n,max_len = 0;
    for (std::size_t i = 0; i < queries.size(); ++i) {
        const auto& q = queries[i];
        if (q.min_length == 0 || q.max_length < q.min_length)
            throw std::invalid_argument("subarray aggregate band lengths");
        if (q.min_length > n || less(q.high,q.low)) continue;
        min_len = std::min(min_len,q.min_length);
        max_len = std::max(max_len,std::min(n,q.max_length));
        events.push_back({i,false});
        events.push_back({i,true});
    }
    if (events.empty()) return answer;
    const auto bound = [&](Event e) -> const T& {
        return e.inclusive ? queries[e.i].high : queries[e.i].low;
    };
    std::sort(events.begin(),events.end(),[&](Event a,Event b) {
        if (less(bound(a),bound(b))) return true;
        if (less(bound(b),bound(a))) return false;
        return a.inclusive < b.inclusive;  // strict lower event must precede inclusive upper
    });

    struct Band { std::size_t l,r; T value; };
    std::vector<Band> bands;
    SubarrayFoldRuns<T,Op,Equal> suffix(std::move(op),std::move(equal));
    for (const auto& value : values) {
        suffix.append(value);
        const auto end = suffix.size();
        for (const auto& run : suffix.runs()) {
            // Positions of the left endpoint map to 0-based indices of lengths.
            const auto l = std::max(min_len-1,end-run.last);
            const auto r = std::min(max_len,end-run.first);
            if (l < r) bands.push_back({l,r,run.value});
        }
    }
    std::sort(bands.begin(),bands.end(),[&](const Band& a,const Band& b) {
        return less(a.value,b.value);
    });

    RangeFenwickTree<Count> lengths(max_len-min_len+1);
    std::size_t i = 0;
    for (const auto e : events) {
        const auto& cut = bound(e);
        while (i < bands.size() &&
                (e.inclusive ? !less(cut,bands[i].value) : less(bands[i].value,cut))) {
            const auto& b = bands[i++];
            lengths.add(b.l-(min_len-1),b.r-(min_len-1),1);
        }
        const auto& q = queries[e.i];
        const auto count = lengths.sum(q.min_length-min_len,std::min(max_len,q.max_length)-(min_len-1));
        // Unsigned differences allow the lower event to precede its upper event.
        if (e.inclusive) answer[e.i] += count;
        else answer[e.i] -= count;
    }
    return answer;
}

}  // namespace eez::daily
