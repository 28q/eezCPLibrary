#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/KBestIntervalSchedules.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/KBestIntervalSchedules.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct RankedScheduleInterval { std::int64_t start,end,weight; };
struct RankedIntervalSchedule {
    std::int64_t weight;
    std::vector<std::size_t> indices;
};

inline std::vector<RankedIntervalSchedule> k_best_interval_schedules(
    std::span<const RankedScheduleInterval> intervals,std::size_t k) {
    using I=std::int64_t;
    if (!k) return {};
    struct Job { I start,end,weight;std::size_t id; };
    std::vector<Job> a;
    for (std::size_t i=0;i<intervals.size();++i) {
        auto [l,r,w]=intervals[i];
        if (l>=r) throw std::invalid_argument("empty ranked schedule interval");
        a.push_back({l,r,w,i});
    }
    std::sort(a.begin(),a.end(),[](auto l,auto r) {return l.end==r.end?l.id<r.id:l.end<r.end;});
    std::vector<I> ends;
    for(auto x:a)ends.push_back(x.end);
    struct Chain { std::size_t item,prev; };
    struct Entry { I weight;std::size_t path; };
    std::vector<Chain> pool{{0,0}};
    std::vector<std::vector<Entry>> dp(a.size()+1);
    dp[0].push_back({0,0});
    const auto add=[](I x,I y) {
        if ((y>0&&x>std::numeric_limits<I>::max()-y) ||
            (y<0&&x<std::numeric_limits<I>::min()-y))
            throw std::overflow_error("ranked schedule weight");
        return x+y;
    };
    for (std::size_t i=0;i<a.size();++i) {
        const auto x=a[i];
        const auto p=std::upper_bound(ends.begin(),ends.end(),x.start)-ends.begin();
        const auto& skip=dp[i];const auto& compatible=dp[p];
        auto& cur=dp[i+1];
        std::size_t j=0,t=0;
        while(cur.size()<k && (j<skip.size()||t<compatible.size())){
            if(t==compatible.size() || (j<skip.size()&&skip[j].weight>=add(compatible[t].weight,x.weight))){
                cur.push_back(skip[j++]);continue;
            }
            const auto other=compatible[t++];
            pool.push_back({x.id,other.path});
            cur.push_back({add(other.weight,x.weight),pool.size()-1});
        }
    }
    std::vector<RankedIntervalSchedule> result;
    for(auto e:dp.back()){
        RankedIntervalSchedule x{e.weight,{}};
        for(auto t=e.path;t;t=pool[t].prev)x.indices.push_back(pool[t].item);
        std::reverse(x.indices.begin(),x.indices.end());
        result.push_back(std::move(x));
    }
    return result;
}

} // namespace eez::daily
