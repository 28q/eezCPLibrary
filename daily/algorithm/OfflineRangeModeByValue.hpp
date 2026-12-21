#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeModeByValue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeModeByValue.hpp.html
#include "MoOrder.hpp"
#include "MoWithUpdates.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
struct RangeModeByValueQuery {
    TimedRange range;
    std::optional<T> low, high;            // Unbounded sides are nullopt.
    std::size_t kth = 0;                  // Zero-based among tied keys in comparator order.
};

template<class T>
struct RangeModeByValueResult {
    int frequency = 0, tied = 0;
    std::optional<T> first, last, kth;
};

namespace detail {
class RangeModeByValueTree {
    struct Peak {
        int frequency = 0, tied = 0;
        friend bool operator==(Peak,Peak) = default;
    };

    static Peak join(Peak a, Peak b) {
        if (a.frequency != b.frequency) return a.frequency > b.frequency ? a : b;
        return {a.frequency,a.tied+b.tied};
    }

    std::size_t base_ = 1;
    std::vector<Peak> tree_;

    std::size_t select(std::size_t p, int maximum, int rank) const {
        while (p < base_) {
            p *= 2;
            const auto left = tree_[p].frequency == maximum ? tree_[p].tied : 0;
            if (rank >= left) { rank -= left; ++p; }
        }
        return p-base_;
    }
public:
    explicit RangeModeByValueTree(std::size_t keys) {
        while (base_ < keys) {
            if (base_ > tree_.max_size()/4) throw std::length_error("range mode tree size");
            base_ *= 2;
        }
        tree_.resize(2*base_);
    }

    void update(std::size_t key, int difference) {
        auto p = base_+key;
        const int f = tree_[p].frequency+difference;
        tree_[p] = {f,f != 0};
        for (p /= 2; p; p /= 2) {
            const auto next = join(tree_[2*p],tree_[2*p+1]);
            if (next == tree_[p]) break;
            tree_[p] = next;
        }
    }

    template<class T>
    RangeModeByValueResult<T> result(std::size_t l,std::size_t r,std::size_t k,
                                   const std::vector<T>& keys) const {
        if (l >= r) return {};
        constexpr auto bits = std::numeric_limits<std::size_t>::digits;
        std::array<std::size_t,bits> left, right;
        std::size_t nl = 0, nr = 0;
        Peak maximum;
        for (l += base_, r += base_; l < r; l /= 2, r /= 2) {
            if (l%2) {
                maximum = join(maximum,tree_[l]);
                left[nl++] = l++;
            }
            if (r%2) {
                maximum = join(maximum,tree_[--r]);
                right[nr++] = r;
            }
        }
        if (!maximum.frequency) return {};
        const auto ranked = [&](int rank) {
            for (std::size_t i = 0; i < nl+nr; ++i) {
                const auto p = i < nl ? left[i] : right[nl+nr-1-i];
                if (tree_[p].frequency != maximum.frequency) continue;
                if (rank < tree_[p].tied) return select(p,maximum.frequency,rank);
                rank -= tree_[p].tied;
            }
            throw std::logic_error("range mode rank invariant");
        };
        RangeModeByValueResult<T> answer{maximum.frequency,maximum.tied,
            keys[ranked(0)],keys[ranked(maximum.tied-1)],std::nullopt};
        if (k < static_cast<std::size_t>(maximum.tied)) answer.kth = keys[ranked(static_cast<int>(k))];
        return answer;
    }
};
} // namespace detail

template<class T,class Less = std::less<>>
std::vector<RangeModeByValueResult<T>> offline_range_mode_by_value(
    std::span<const T> initial,std::span<const MoPointAssignment<T>> changes,
    std::span<const RangeModeByValueQuery<T>> queries,Less less = {}) {
    if (!std::in_range<int>(initial.size())) throw std::length_error("range mode array length");
    const auto n = static_cast<int>(initial.size());
    for (const auto& change : changes)
        if (change.index < 0 || change.index >= n) throw std::out_of_range("range mode assignment");
    for (const auto& q : queries)
        if (q.range.l < 0 || q.range.l > q.range.r || q.range.r > n || q.range.time > changes.size())
            throw std::out_of_range("range mode query");
    if (queries.empty()) return {};
    std::vector<T> keys(initial.begin(),initial.end());
    for (const auto& c : changes) keys.push_back(c.value);
    // Keep the first supplied representative of equivalent keys.
    std::stable_sort(keys.begin(),keys.end(),less);
    keys.erase(std::unique(keys.begin(),keys.end(),[&](const T& a,const T& b) {
        return !less(a,b) && !less(b,a);
    }),keys.end());
    const auto lower = [&](const T& x) {
        return static_cast<std::size_t>(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin());
    };
    const auto upper = [&](const T& x) {
        return static_cast<std::size_t>(std::upper_bound(keys.begin(),keys.end(),x,less)-keys.begin());
    };
    std::vector<std::size_t> a;
    a.reserve(initial.size());
    for (const auto& x : initial) a.push_back(lower(x));
    std::vector<std::pair<std::size_t,std::size_t>> bands;
    bands.reserve(queries.size());
    for (const auto& q : queries) {
        if (q.low && q.high && less(*q.high,*q.low)) bands.emplace_back(0,0);
        else bands.emplace_back(q.low ? lower(*q.low) : 0,q.high ? upper(*q.high) : keys.size());
    }

    std::vector<RangeModeByValueResult<T>> ans(queries.size());
    struct State {
        const std::vector<T>& keys;
        const std::vector<std::size_t>& a;
        const std::vector<std::pair<std::size_t,std::size_t>>& bands;
        std::span<const RangeModeByValueQuery<T>> queries;
        std::vector<RangeModeByValueResult<T>>& ans;
        detail::RangeModeByValueTree tree;
        void add_left(int i) { tree.update(a[i],1); }
        void add_right(int i) { add_left(i); }
        void remove_left(int i) { tree.update(a[i],-1); }
        void remove_right(int i) { remove_left(i); }
        void add_left(int,std::size_t v) { tree.update(v,1); }
        void add_right(int i,std::size_t v) { add_left(i,v); }
        void remove_left(int,std::size_t v) { tree.update(v,-1); }
        void remove_right(int i,std::size_t v) { remove_left(i,v); }
        void replace(int,std::size_t from,std::size_t to) {
            if (from != to) { tree.update(from,-1); tree.update(to,1); }
        }
        void answer(std::size_t i) {
            const auto [l,r] = bands[i];
            ans[i] = tree.template result<T>(l,r,queries[i].kth,keys);
        }
    } state{keys,a,bands,queries,ans,detail::RangeModeByValueTree(keys.size())};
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
        for (const auto& c : changes) edits.push_back({c.index,lower(c.value)});
        run_mo_with_updates<std::size_t>(a,edits,ranges,state);
    }
    return ans;
}

} // namespace eez::daily
