#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneHubMonochromeBranches.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneHubMonochromeBranches.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<int> one_hub_monochrome_branches(const std::vector<int>& p,const std::vector<int>& color){
    using namespace transport_detail;Tree t(p);check(p.size()==color.size());std::vector<int> count(t.n),good;int bad=0;
    for(int v:t.order)if(v!=t.root && color[v]!=color[p[v]]){++bad;++count[v];++count[p[v]];}
    for(int v=0;v<t.n;++v)if(count[v]==bad)good.push_back(v);
    return good;
}
} // namespace eez::daily
