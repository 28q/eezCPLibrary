#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpacetimeOneShotPickups.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SpacetimeOneShotPickups.hpp.html
#include "detail/TransportTree.hpp"
#include <map>
#include <tuple>

namespace eez::daily {
struct SpacetimeOneShotPickups {
    struct Event{std::uint32_t time;std::int32_t position;std::uint32_t count;bool worker;};
    static std::uint64_t maximum(std::span<const Event> events){
        using I=std::int64_t;using U=std::uint64_t;(void)transport_detail::size(events.size());std::vector<std::tuple<I,bool,I,U>> a;
        for(auto[t,x,q,w]:events)a.emplace_back(I(t)+x,!w,I(t)-x,q);
        std::sort(a.begin(),a.end());std::map<I,U> available;U ans=0;
        for(auto[u,item,v,count]:a){(void)u;if(!item){available[v]+=count;continue;}
            while(count){auto it=available.upper_bound(v);if(it==available.begin())break;--it;
                U z=std::min(count,it->second);count-=z;it->second-=z;ans+=z;if(!it->second)available.erase(it);}}
        return ans;
    }
};
} // namespace eez::daily
