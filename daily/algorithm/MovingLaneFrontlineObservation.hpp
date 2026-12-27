#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovingLaneFrontlineObservation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MovingLaneFrontlineObservation.hpp.html
#include "detail/TransportTree.hpp"
#include <set>
#include <tuple>

namespace eez::daily {
struct MovingLaneFrontlineObservation {
    using U=std::uint64_t;struct Runner{std::uint32_t back;int depth;std::uint32_t unit_time;};
    static std::vector<int> visible(std::span<const Runner> runners){
        using namespace transport_detail;int n=size(runners.size());std::set<int>depth;std::vector<std::tuple<U,bool,int>>events;
        for(int i=0;i<n;++i){auto [b,z,r]=runners[i];check(b>0&&r>0&&depth.insert(z).second);events.emplace_back(U(b-1)*r,true,i);events.emplace_back(U(b)*r,false,i);}
        std::sort(events.begin(),events.end());std::set<std::pair<int,int>> active;std::vector<bool>seen(n);
        for(std::size_t j=0;j<events.size();){auto time=std::get<0>(events[j]);do{auto[t,start,i]=events[j++];(void)t;auto key=std::pair{runners[i].depth,i};
                if(start)active.insert(key);else active.erase(key);}while(j<events.size()&&std::get<0>(events[j])==time);
            if(j<events.size()&&!active.empty())seen[active.begin()->second]=true;}
        std::vector<int> ans;for(int i=0;i<n;++i)if(seen[i])ans.push_back(i);
        return ans;
    }
};
} // namespace eez::daily
