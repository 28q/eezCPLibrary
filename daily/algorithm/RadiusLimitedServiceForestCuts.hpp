#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RadiusLimitedServiceForestCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RadiusLimitedServiceForestCuts.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct RadiusLimitedServiceForestCuts {
    static std::optional<std::vector<int>> cuts(std::span<const int> p,std::span<const int> stations,int radius){
        using namespace transport_detail;Tree t(p);check(radius>=0);std::vector<int>owner(t.n,-1),d(t.n),q;
        for(int s:stations){check(0<=s&&s<t.n);if(owner[s]<0){owner[s]=s;q.push_back(s);}}
        for(std::size_t i=0;i<q.size();++i){int u=q[i];if(d[u]>=radius)continue;auto extend=[&](int v){if(v>=0&&owner[v]<0){owner[v]=owner[u];d[v]=d[u]+1;q.push_back(v);}};
            extend(p[u]);for(int v:t.child[u])extend(v);}
        if(q.size()!=p.size())return {};
        std::vector<int> a;for(int i=0;i<t.n;++i)if(p[i]>=0&&owner[i]!=owner[p[i]])a.push_back(i);
        return a;
    }
};
} // namespace eez::daily
