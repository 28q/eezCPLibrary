#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WhiteComponentExpansionScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteComponentExpansionScore.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::pair<std::int64_t,int> white_component_expansion_score(const std::vector<int>& p){
    using namespace transport_detail;Tree t(p);using I=std::int64_t;std::vector<int> part(t.n,1);std::vector<I> score(t.n);
    score[t.root]=t.n;for(int d:t.depth)score[t.root]+=d;
    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)part[p[*it]]+=part[*it];
    int best=t.root;for(int v:t.order){if(p[v]>=0)score[v]=score[p[v]]+t.n-2*I(part[v]);if(score[v]>score[best])best=v;}
    return {score[best],best};
}
} // namespace eez::daily
