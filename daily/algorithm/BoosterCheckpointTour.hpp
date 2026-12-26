#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoosterCheckpointTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoosterCheckpointTour.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>
#include <cmath>
#include <utility>

namespace eez::daily {
inline double booster_checkpoint_tour(std::span<const std::pair<int,int>> required,
                                         std::span<const std::pair<int,int>> boosts) {
    if(required.size()>20||boosts.size()>20-required.size())throw std::length_error("at most 20 checkpoints");
    if(required.empty())return 0.;
    std::vector<std::pair<int,int>> p(required.begin(),required.end());p.insert(p.end(),boosts.begin(),boosts.end());
    int n=static_cast<int>(p.size());unsigned all=1u<<n,must=(1u<<required.size())-1;
    std::vector<double> origin(n),between(n*n);
    for(int i=0;i<n;++i){origin[i]=std::hypot(double(p[i].first),double(p[i].second));
        for(int j=0;j<n;++j)between[i*n+j]=std::hypot(double(p[i].first)-p[j].first,double(p[i].second)-p[j].second);}
    const double inf=std::numeric_limits<double>::infinity();
    std::vector<double>d(std::size_t(all)*n,inf);
    for(int i=0;i<n;++i)d[(1u<<i)*n+i]=origin[i];
    double best=inf;
    for(unsigned mask=1;mask<all;++mask){
        double pace=std::ldexp(1.,-std::popcount(mask&~must));
        for(unsigned used=mask;used;used&=used-1){int i=std::countr_zero(used);
            const double now=d[mask*n+i];if((mask&must)==must)best=std::min(best,now+pace*origin[i]);
            for(unsigned todo=(all-1)^mask;todo;todo&=todo-1){int j=std::countr_zero(todo);
                auto& dest=d[(mask|(1u<<j))*n+j];dest=std::min(dest,now+pace*between[i*n+j]);}
        }
    }return best;
}
} // namespace eez::daily
