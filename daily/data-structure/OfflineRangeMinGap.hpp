#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineRangeMinGap.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineRangeMinGap.hpp.html
#include "../algorithm/MoOrder.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct RangeMinGapAnswer {
    std::uint64_t gap;
    int first,second;
    bool operator==(const RangeMinGapAnswer&) const=default;
};

// Minimum absolute difference of two distinct positions in each range.
// Among optimum pairs returns the lexicographically first sorted index pair.
inline std::vector<std::optional<RangeMinGapAnswer>> offline_range_min_gap(
    std::span<const std::int64_t> a,std::span<const std::pair<int,int>> ranges) {
    if (!std::in_range<int>(a.size())) throw std::length_error("range min gap length");
    const int n=static_cast<int>(a.size());
    for (const auto& [l,r]:ranges)
        if (l<0 || l>r || r>n) throw std::out_of_range("range min gap interval");
    using Entry=std::pair<std::int64_t,int>;
    using Gap=std::tuple<std::uint64_t,int,int>;
    auto gap=[](Entry a,Entry b) -> Gap {
        return {std::uint64_t(b.first)-std::uint64_t(a.first),
                std::min(a.second,b.second),std::max(a.second,b.second)};
    };
    std::set<Entry> entries;
    std::set<Gap> gaps;
    auto insert=[&](int i) {
        auto it=entries.emplace(a[i],i).first,succ=std::next(it);
        if (it!=entries.begin()) {
            auto prev=std::prev(it);
            if (succ!=entries.end()) gaps.erase(gap(*prev,*succ));
            gaps.insert(gap(*prev,*it));
        }
        if (succ!=entries.end()) gaps.insert(gap(*it,*succ));
    };
    auto erase=[&](int i) {
        auto it=entries.find({a[i],i}),succ=std::next(it);
        if (it!=entries.begin()) {
            auto prev=std::prev(it);
            gaps.erase(gap(*prev,*it));
            if (succ!=entries.end()) gaps.insert(gap(*prev,*succ));
        }
        if (succ!=entries.end()) gaps.erase(gap(*it,*succ));
        entries.erase(it);
    };
    int l=0,r=0;
    std::vector<std::optional<RangeMinGapAnswer>> answers(ranges.size());
    for (auto i:mo_order(n,ranges)) {
        auto [ql,qr]=ranges[i];
        while (l>ql) insert(--l);
        while (r<qr) insert(r++);
        while (l<ql) erase(l++);
        while (r>qr) erase(--r);
        if (!gaps.empty()) {
            auto [d,x,y]=*gaps.begin();
            answers[i]=RangeMinGapAnswer{d,x,y};
        }
    }
    return answers;
}

} // namespace eez::daily
