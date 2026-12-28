#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MeetingHubFlightWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MeetingHubFlightWindow.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct MeetingHubFlightWindow {
    struct Flight{int day,city;bool inbound;std::uint32_t fare;};
    static std::optional<std::uint64_t> minimum(int cities,int days,std::vector<Flight> f){
        using U=std::uint64_t;transport_detail::check(cities>0&&days>=0);
        for(auto x:f)transport_detail::check(x.city>=0&&x.city<cities);
        std::sort(f.begin(),f.end(),[](auto a,auto b){return a.day<b.day;});
        auto scan=[&](bool in){
            std::vector<std::pair<int,U>> s;std::vector<std::optional<U>> best(cities);int got=0;U sum=0;
            for(auto x:f)if(x.inbound==in){auto& v=best[x.city];
                if(!v){v=x.fare;sum+=*v;++got;}else if(x.fare<*v){sum-=*v-x.fare;v=x.fare;}
                if(got==cities){if(!s.empty()&&s.back().first==x.day)s.back().second=sum;else s.emplace_back(x.day,sum);}
            }
            return s;
        };
        auto inbound=scan(true);std::reverse(f.begin(),f.end());auto out=scan(false);std::reverse(out.begin(),out.end());
        std::optional<U>ans;
        for(auto[d,b]:inbound){std::int64_t e=std::int64_t(d)+days+1;
            auto it=std::lower_bound(out.begin(),out.end(),e,[](auto p,auto date){return p.first<date;});
            if(it!=out.end()){U total=b+it->second;if(!ans||total<*ans)ans=total;}
        }
        return ans;
    }
};
} // namespace eez::daily
