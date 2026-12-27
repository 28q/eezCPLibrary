#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstRoadPrefixForStationBand.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstRoadPrefixForStationBand.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionHistory.hpp"
#include "../data-structure/SegmentTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
class FirstRoadPrefixForStationBand {
    struct Max{long long operator()(long long a,long long b)const{return std::max(a,b);}};
    int n;SegmentTree<long long,Max> times;
    static std::vector<long long> adjacent(int n,std::span<const std::pair<int,int>> e){
        UnionHistory h(n,e);std::vector<long long> a;for(int i=1;i<n;++i){
            auto f=h.first_connected(i-1,i);a.push_back(f?*f:std::numeric_limits<long long>::max());}
        return a;
    }
public:
    FirstRoadPrefixForStationBand(int stations,std::span<const std::pair<int,int>> e):n(stations),times(adjacent(n,e),0,Max{}){}
    std::optional<int> first(int l,int r)const{
        transport_detail::check(0<=l&&l<=r&&r<n);auto x=times.fold(l,r);
        return x==std::numeric_limits<long long>::max()?std::nullopt:std::optional<int>(int(x));
    }
};
} // namespace eez::daily
