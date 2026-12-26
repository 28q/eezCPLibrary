#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncidentRoadColorToggles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncidentRoadColorToggles.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct ColoredToggleRoad{int a,b,color;};
struct IncidentRoadTogglePlan{int color;std::vector<int>vertices;};
inline std::optional<IncidentRoadTogglePlan> incident_road_color_toggles(int n,const std::vector<ColoredToggleRoad>&roads){
    using namespace transport_detail;check(n>=0);std::vector<std::vector<std::pair<int,int>>>g(n);for(auto[a,b,c]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b&&(c==0||c==1));g[a].emplace_back(b,c);g[b].emplace_back(a,c);}
    std::optional<IncidentRoadTogglePlan>best;for(int target:{0,1}){bool good=true;std::vector<int>value(n,-1),ans;
        for(int s=0;s<n&&good;++s)if(value[s]<0){std::vector<int>q{s};value[s]=0;int ones=0;for(std::size_t i=0;i<q.size()&&good;++i){int u=q[i];ones+=value[u];
                for(auto[v,c]:g[u]){int x=value[u]^c^target;if(value[v]<0){value[v]=x;q.push_back(v);}else if(value[v]!=x){good=false;break;}}}
            bool chosen=ones<=size(q.size())-ones;for(int v:q)if(value[v]==chosen)ans.push_back(v);}
        if(good&&(!best||ans.size()<best->vertices.size()))best=IncidentRoadTogglePlan{target,std::move(ans)};}
    return best;
}
} // namespace eez::daily
