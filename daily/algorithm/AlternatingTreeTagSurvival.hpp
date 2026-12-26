#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTreeTagSurvival.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreeTagSurvival.hpp.html
#include "detail/TransportTreeHops.hpp"

namespace eez::daily {
inline int alternating_tree_tag_survival(const std::vector<int>& p,int runner,int pursuer){
    using namespace transport_detail;Tree t(p);check(runner!=pursuer);
    auto u=tree_hops(t,p,runner),v=tree_hops(t,p,pursuer);int best=0;
    for(int i=0;i<t.n;++i)if(u.distance[i]<v.distance[i])best=std::max(best,v.distance[i]-1);
    return best;
}
} // namespace eez::daily
