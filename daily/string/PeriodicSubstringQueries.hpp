#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PeriodicSubstringQueries.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PeriodicSubstringQueries.hpp.html

#include "Runs.hpp"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

// Precondition: runs contains the true maximal runs of the sequence.
// Returns a covering run of minimum period when [l,r) has at least two
// repetitions' worth of characters (length >= 2*period).
inline std::vector<std::optional<Run>> periodic_substring_queries(
    int n,std::span<const Run> runs,std::span<const std::pair<int,int>> queries) {
    if(n<0) throw std::invalid_argument("negative sequence size");
    std::vector<int> right;
    right.reserve(runs.size());
    for(auto [p,l,r]:runs) {
        if(l<0 || l>r || r>n || p<=0 || p>(r-l)/2)
            throw std::invalid_argument("invalid run structure");
        right.push_back(r);
    }
    for(auto [l,r]:queries) if(l<0 || l>r || r>n)
        throw std::out_of_range("invalid substring range");
    std::sort(right.begin(),right.end());
    right.erase(std::unique(right.begin(),right.end()),right.end());
    std::vector<std::size_t> rs(runs.size()),qs(queries.size());
    std::iota(rs.begin(),rs.end(),std::size_t{0});
    std::iota(qs.begin(),qs.end(),std::size_t{0});
    std::sort(rs.begin(),rs.end(),[&](auto a,auto b){return runs[a].left<runs[b].left;});
    std::sort(qs.begin(),qs.end(),[&](auto a,auto b){return queries[a].first<queries[b].first;});
    const auto none=runs.size();
    std::vector<std::size_t> bit(right.size()+1,none);
    auto better=[&](auto a,auto b) {
        if(a==none) return b;
        if(b==none) return a;
        return runs[a]<runs[b]?a:b;
    };
    // Reverse compression turns right >= x into a Fenwick prefix query.
    auto rank=[&](int x) {
        return std::size_t(right.end()-std::lower_bound(right.begin(),right.end(),x));
    };
    std::vector<std::optional<Run>> ans(queries.size());
    std::size_t j=0;
    for(auto qi:qs) {
        auto [l,r]=queries[qi];
        if(r-l<2) continue;
        while(j<rs.size() && runs[rs[j]].left<=l) {
            auto id=rs[j++];
            for(auto i=rank(runs[id].right);i<bit.size();i+=i&-i)
                bit[i]=better(bit[i],id);
        }
        auto best=none;
        for(auto i=rank(r);i;i-=i&-i) best=better(best,bit[i]);
        if(best!=none && runs[best].period<=(r-l)/2) ans[qi]=runs[best];
    }
    return ans;
}

inline std::vector<std::optional<Run>> periodic_substring_queries(
    std::string_view text,std::span<const std::pair<int,int>> queries) {
    if(text.size()>=std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("periodic substring index too large");
    auto runs=enumerate_runs(text);
    return periodic_substring_queries(int(text.size()),runs,queries);
}

} // namespace eez::daily
