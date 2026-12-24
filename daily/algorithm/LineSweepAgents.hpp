#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineSweepAgents.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LineSweepAgents.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct LineSweepPlan {
    std::int64_t time;
    struct Trip {int agent;std::int32_t first,last;};
    std::vector<Trip> trips; // from the named agent via first to last
};
inline std::optional<LineSweepPlan> line_sweep_agents(std::span<const std::int32_t> agents,
        std::span<const std::int32_t> targets) {
    using namespace transport_detail;using I=std::int64_t;
    if(targets.empty())return LineSweepPlan{0,{}};
    if(agents.empty())return std::nullopt;
    std::vector<std::pair<std::int32_t,int>> a;std::vector<std::int32_t> p(targets.begin(),targets.end());
    for(int i=0,n=size(agents.size());i<n;++i)a.emplace_back(agents[i],i);
    std::sort(p.begin(),p.end());std::sort(a.begin(),a.end());
    auto cover=[&](I time,LineSweepPlan* plan){
        std::size_t j=0;
        for(auto [xx,id]:a) {
            if(j==p.size())break;
            const I x=xx,l=p[j],d=std::max<I>(0,x-l);
            if(d>time)return false;
            const bool left=time-2*d >= (time-d)/2;
            const I reach=x+(left?time-2*d:(time-d)/2);
            const auto b=j;while(j<p.size() && p[j]<=reach)++j;
            if(plan && b<j)plan->trips.push_back({id,left?p[b]:p[j-1],left?p[j-1]:p[b]});
        }
        return j==p.size();
    };
    I lo=-1,hi=2*(I(std::max(a.back().first,p.back()))-std::min(a.front().first,p.front()));
    while(hi-lo>1){I m=lo+(hi-lo)/2;if(cover(m,nullptr))hi=m;else lo=m;}
    LineSweepPlan ans{hi,{}};cover(hi,&ans);return ans;
}
}
