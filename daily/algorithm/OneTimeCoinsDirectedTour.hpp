#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeCoinsDirectedTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeCoinsDirectedTour.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/StronglyConnectedComponents.hpp"
#include <utility>

namespace eez::daily {
inline std::uint64_t one_time_coins_directed_tour(const std::vector<std::uint32_t>& coins,const std::vector<std::pair<int,int>>& arcs){
    using namespace transport_detail;int n=size(coins.size());std::vector<std::vector<int>> g(n);
    for(auto[a,b]:arcs){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);}
    auto s=strongly_connected_components(g);std::vector<U> value(s.groups.size()),prior(s.groups.size());
    for(int v=0;v<n;++v)value[s.id[v]]+=coins[v];
    U best=0;for(std::size_t i=0;i<value.size();++i){U sum=prior[i]+value[i];best=std::max(best,sum);for(int j:s.dag[i])prior[j]=std::max(prior[j],sum);}
    return best;
}
} // namespace eez::daily
