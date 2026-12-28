#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictlyPositiveEnergyItinerary.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictlyPositiveEnergyItinerary.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct StrictlyPositiveEnergyItinerary {
    static bool can(const std::vector<std::int32_t>& gain,const std::vector<std::pair<int,int>>& arcs,int s,int t,std::uint32_t initial) {
        using namespace transport_detail;int n=size(gain.size());check(s>=0&&s<n&&t>=0&&t<n&&initial>0);std::vector<std::vector<int>>rev(n);for(auto[u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);rev[v].push_back(u);}
        std::vector<bool>to(n);std::vector<int>q{t};to[t]=true;for(std::size_t i=0;i<q.size();++i)for(int u:rev[q[i]])if(!to[u]){to[u]=true;q.push_back(u);}
        std::vector<std::int64_t>d(n);d[s]=initial;for(int k=0;k<n;++k){if(d[t])return true;auto nxt=d;bool changed=false;
            for(auto [u,v]:arcs)if(to[v]&&d[u]>0){auto w=d[u]+gain[v];if(w>nxt[v]){nxt[v]=w;changed=true;}}
            if(!changed)return false;
            if(k==n-1)return true;
            d.swap(nxt);}
        return false;
    }
};
} // namespace eez::daily
