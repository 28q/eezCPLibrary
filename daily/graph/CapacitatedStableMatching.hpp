#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CapacitatedStableMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/CapacitatedStableMatching.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct CapacitatedStableMatching {
    std::vector<int> resident_match;
    std::vector<std::vector<int>> assigned;
};

inline CapacitatedStableMatching capacitated_stable_matching(
    std::span<const std::vector<int>> resident_preference,
    std::span<const std::vector<int>> facility_preference,
    std::span<const std::size_t> capacity) {
    using Id=std::size_t;
    using Entry=std::pair<int,int>;
    constexpr Id limit=std::numeric_limits<int>::max();
    if(resident_preference.size()>limit || facility_preference.size()>limit)
        throw std::length_error("capacitated matching size");
    const int nr=static_cast<int>(resident_preference.size()),nf=static_cast<int>(facility_preference.size());
    if(capacity.size()!=Id(nf)) throw std::invalid_argument("wrong capacity count");
    std::vector<int> stamp(nf,-1);
    for(int r=0;r<nr;++r) for(int f:resident_preference[r]) {
        if(f<0 || f>=nf) throw std::out_of_range("resident preference");
        if(stamp[f]==r) throw std::invalid_argument("duplicate resident preference");
        stamp[f]=r;
    }
    std::vector<std::vector<Entry>> rank(nf);
    stamp.assign(nr,-1);
    for(int f=0;f<nf;++f) {
        auto& table=rank[f];
        table.reserve(facility_preference[f].size());
        for(int r:facility_preference[f]) {
            if(r<0 || r>=nr) throw std::out_of_range("facility preference");
            if(stamp[r]==f) throw std::invalid_argument("duplicate facility preference");
            stamp[r]=f;
            table.emplace_back(r,static_cast<int>(table.size()));
        }
        std::sort(table.begin(),table.end());
    }
    std::vector<std::priority_queue<Entry>> accepted(nf);
    std::vector<Id> cursor(nr);
    std::queue<int> free;
    for(int r=0;r<nr;++r) free.push(r);
    CapacitatedStableMatching result{std::vector<int>(nr,-1),std::vector<std::vector<int>>(nf)};
    while(!free.empty()) {
        const int r=free.front();free.pop();
        while(cursor[r]<resident_preference[r].size()) {
            const int f=resident_preference[r][cursor[r]++];
            if(!capacity[f]) continue;
            const auto it=std::lower_bound(rank[f].begin(),rank[f].end(),Entry{r,-1});
            if(it==rank[f].end() || it->first!=r) continue;
            auto& holder=accepted[f];
            if(holder.size()==capacity[f]) {
                if(it->second>=holder.top().first) continue;
                const int drop=holder.top().second;
                holder.pop();result.resident_match[drop]=-1;free.push(drop);
            }
            holder.emplace(it->second,r);result.resident_match[r]=f;
            break;
        }
    }
    for(int f=0;f<nf;++f) {
        while(!accepted[f].empty()) {
            result.assigned[f].push_back(accepted[f].top().second);accepted[f].pop();
        }
        std::reverse(result.assigned[f].begin(),result.assigned[f].end());
    }
    return result;
}

}  // namespace eez::daily
