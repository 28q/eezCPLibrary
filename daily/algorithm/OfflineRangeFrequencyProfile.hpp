#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeFrequencyProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeFrequencyProfile.hpp.html
#include "MoOrder.hpp"
#include "MoWithUpdates.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct RangeFrequencyQuery {
    TimedRange range;  // [l,r) after the first time assignments.
    std::size_t min_frequency = 1;
    std::size_t max_frequency = std::numeric_limits<std::size_t>::max();
    std::optional<std::size_t> kth_rank = std::nullopt;  // 0 = largest positive frequency.
};
struct RangeFrequencyProfile {
    std::size_t distinct, singleton, in_band, mode_frequency, h_index;
    std::uint64_t equal_pairs;
    std::optional<std::size_t> kth_frequency;
    friend bool operator==(const RangeFrequencyProfile&, const RangeFrequencyProfile&) = default;
};

template<class T, class Less = std::less<>>
std::vector<RangeFrequencyProfile> offline_range_frequency_profile(
    std::span<const T> initial, std::span<const MoPointAssignment<T>> changes,
    std::span<const RangeFrequencyQuery> queries, Less less = {}) {
    if (initial.size() > std::numeric_limits<std::int32_t>::max() ||
        !std::in_range<int>(initial.size())) throw std::length_error("frequency profile array");
    const auto n = int(initial.size());
    for (auto q : queries) {
        const auto [l,r,t] = q.range;
        if (l < 0 || l > r || r > n || t > changes.size())
            throw std::out_of_range("frequency profile query");
        if (!q.min_frequency || q.min_frequency > q.max_frequency)
            throw std::invalid_argument("frequency profile band");
    }
    for (const auto& c : changes)
        if (c.index < 0 || c.index >= n) throw std::out_of_range("frequency profile change");
    if (queries.empty()) return {};
    std::vector<T> keys(initial.begin(),initial.end());
    for (const auto& c : changes) keys.push_back(c.value);
    std::sort(keys.begin(),keys.end(),less);
    keys.erase(std::unique(keys.begin(),keys.end(),[&](const T& x,const T& y) {
        return !less(x,y) && !less(y,x);
    }),keys.end());
    const auto code = [&](const T& x) {
        return std::size_t(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin());
    };
    std::vector<std::size_t> a;
    a.reserve(initial.size());
    for (const auto& x : initial) a.push_back(code(x));
    std::vector<RangeFrequencyProfile> ans(queries.size());
    struct State {
        const std::vector<std::size_t>& initial;
        std::span<const RangeFrequencyQuery> queries;
        std::vector<RangeFrequencyProfile>& result;
        std::vector<std::size_t> freq, at_least;
        std::size_t mode = 0, h = 0;
        std::uint64_t pairs = 0;

        void add(std::size_t id) {
            auto& f = freq[id];
            pairs += f;
            ++at_least[++f];  // Only the threshold being crossed changes.
            mode = std::max(mode,f);
            if (h < mode && at_least[h+1] > h) ++h;
        }
        void remove(std::size_t id) {
            auto& f = freq[id];
            --at_least[f--];
            pairs -= f;
            if (!at_least[mode]) --mode;
            if (h && at_least[h] < h) --h;
        }
        void add_left(int i, std::size_t v) { (void)i; add(v); }
        void add_right(int i, std::size_t v) { add_left(i,v); }
        void remove_left(int i, std::size_t v) { (void)i; remove(v); }
        void remove_right(int i, std::size_t v) { remove_left(i,v); }
        void add_left(int i) { add(initial[i]); }
        void add_right(int i) { add_left(i); }
        void remove_left(int i) { remove(initial[i]); }
        void remove_right(int i) { remove_left(i); }
        void replace(int, std::size_t from, std::size_t to) {
            if (from != to) { remove(from); add(to); }
        }
        std::size_t above(std::size_t f) const { return f <= mode ? at_least[f] : 0; }
        void answer(std::size_t i) {
            const auto q = queries[i];
            const auto distinct = above(1);
            const auto band = above(q.min_frequency) -
                (q.max_frequency < mode ? above(q.max_frequency+1) : 0);
            std::optional<std::size_t> kth;
            if (q.kth_rank && *q.kth_rank < distinct) {
                std::size_t l = 1, r = mode;
                while (l < r) {
                    const auto m = std::midpoint(r,l);
                    if (at_least[m] > *q.kth_rank) l = m;
                    else r = m-1;
                }
                kth = l;
            }
            result[i] = {distinct, distinct-above(2), band, mode, h, pairs, kth};
        }
    } state{a,queries,ans,std::vector<std::size_t>(keys.size()),
            std::vector<std::size_t>(initial.size()+1)};
    if (changes.empty()) {
        std::vector<std::pair<int,int>> ranges;
        ranges.reserve(queries.size());
        for (const auto& q : queries) ranges.emplace_back(q.range.l,q.range.r);
        run_mo(n,ranges,state);
    } else {
        std::vector<TimedRange> ranges;
        ranges.reserve(queries.size());
        for (const auto& q : queries) ranges.push_back(q.range);
        std::vector<MoPointAssignment<std::size_t>> edits;
        edits.reserve(changes.size());
        for (const auto& c : changes) edits.push_back({c.index,code(c.value)});
        run_mo_with_updates<std::size_t>(a,edits,ranges,state);
    }
    return ans;
}

}  // namespace eez::daily
