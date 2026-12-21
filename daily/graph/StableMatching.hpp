#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/StableMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/StableMatching.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct StableMatching {
    std::vector<int> left_match,right_match;
};

// Preferences are strict, best first. A pair is acceptable only if both list it.
inline StableMatching stable_matching(std::span<const std::vector<int>> left,
                                      std::span<const std::vector<int>> right) {
    using Size=std::size_t;
    constexpr auto max=Size(std::numeric_limits<int>::max());
    if (left.size()>max || right.size()>max) throw std::length_error("stable matching side too large");
    std::vector<int> stamp(right.size(),-1),queue;
    for (int u=0;u<int(left.size());++u) {
        if (!left[u].empty()) queue.push_back(u);
        for (int v:left[u]) {
            if (v<0 || Size(v)>=right.size() || stamp[v]==u)
                throw std::invalid_argument("invalid or duplicate left preference");
            stamp[v]=u;
        }
    }
    std::vector<std::vector<std::pair<int,Size>>> rank(right.size());
    for (Size v=0;v<right.size();++v) {
        for (Size i=0;i<right[v].size();++i) {
            int u=right[v][i];
            if (u<0 || Size(u)>=left.size()) throw std::invalid_argument("invalid right preference");
            rank[v].emplace_back(u,i);
        }
        auto& row=rank[v];
        std::sort(row.begin(),row.end());
        for (Size i=1;i<row.size();++i)
            if (row[i-1].first==row[i].first) throw std::invalid_argument("duplicate right preference");
    }
    StableMatching r{std::vector<int>(left.size(),-1),std::vector<int>(right.size(),-1)};
    std::vector<Size> next(left.size()),chosen(right.size());
    for (Size i=0;i<queue.size();++i) {
        int u=queue[i];
        while (next[u]<left[u].size()) {
            int v=left[u][next[u]++];
            const auto& row=rank[v];
            auto k=std::lower_bound(row.begin(),row.end(),u,[](auto entry,int key) { return entry.first<key; });
            if (k==row.end() || k->first!=u) continue;
            int other=r.right_match[v];
            if (other!=-1 && chosen[v]<k->second) continue;
            if (other!=-1) { r.left_match[other]=-1; queue.push_back(other); }
            r.left_match[u]=v; r.right_match[v]=u; chosen[v]=k->second;
            break;
        }
    }
    return r;
}

} // namespace eez::daily
