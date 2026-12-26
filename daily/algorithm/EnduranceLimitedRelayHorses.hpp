#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EnduranceLimitedRelayHorses.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EnduranceLimitedRelayHorses.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct RelayHorse{std::uint64_t endurance;std::uint32_t speed;};
struct HorseRoad{int from,to;std::uint32_t length;};
class EnduranceLimitedRelayHorses{
    int n_;std::vector<std::vector<long double>> at_;
public:
    EnduranceLimitedRelayHorses(const std::vector<RelayHorse>& horses,const std::vector<HorseRoad>& roads):n_(transport_detail::size(horses.size())),
        at_(n_,std::vector<long double>(n_,std::numeric_limits<long double>::infinity())){
        using namespace transport_detail;const U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>> dist(n_,std::vector<U>(n_,inf));
        for(int i=0;i<n_;++i){check(horses[i].speed>0);dist[i][i]=0;}
        for(auto[a,b,w]:roads){check(a>=0 && a<n_ && b>=0 && b<n_);dist[a][b]=std::min(dist[a][b],U(w));}
        for(int k=0;k<n_;++k)for(int i=0;i<n_;++i)if(dist[i][k]!=inf)for(int j=0;j<n_;++j)if(dist[k][j]!=inf)dist[i][j]=std::min(dist[i][j],dist[i][k]+dist[k][j]);
        for(int i=0;i<n_;++i)for(int j=0;j<n_;++j)if(dist[i][j]!=inf && dist[i][j]<=horses[i].endurance)
            at_[i][j]=static_cast<long double>(dist[i][j])/horses[i].speed;
        for(int k=0;k<n_;++k)for(int i=0;i<n_;++i)for(int j=0;j<n_;++j)at_[i][j]=std::min(at_[i][j],at_[i][k]+at_[k][j]);
    }
    std::optional<long double> time(int a,int b)const{
        transport_detail::check(a>=0 && a<n_ && b>=0 && b<n_);auto z=at_[a][b];if(z==std::numeric_limits<long double>::infinity())return std::nullopt;return z;
    }
};
} // namespace eez::daily
