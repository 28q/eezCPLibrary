#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayTravelClassObservations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayTravelClassObservations.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct OneWayTravelClassObservations {
    static std::optional<std::vector<std::uint64_t>> reconcile(const std::vector<int>& p,const std::vector<std::uint32_t>& home,const std::vector<std::int64_t>& diff) {
        using namespace transport_detail;Tree t(p);check(home.size()==p.size()&&diff.size()==p.size());std::vector<U> total(home.begin(),home.end()),good(t.n);
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;U demand=0;for(int u:t.child[v]){total[v]+=total[u];demand+=good[u];}
            auto s=static_cast<std::int64_t>(total[v]),h=diff[v];if(h < -s||h>s)return std::nullopt;
            U twice=h<0?total[v]-static_cast<U>(-h):total[v]+static_cast<U>(h);
            if(twice%2||twice/2<demand)return std::nullopt;
            good[v]=twice/2;}
        return good;
    }
};
} // namespace eez::daily
