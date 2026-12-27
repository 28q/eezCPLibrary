#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeParentCreditOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeParentCreditOrder.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::pair<std::int64_t,std::vector<int>> one_time_parent_credit_order(const std::vector<int>& p,const std::vector<std::int32_t>& balance){
    using namespace transport_detail;int n=size(p.size());check(p.size()==balance.size());std::vector<int> leaves,count(n);
    for(int v=0;v<n;++v)if(p[v]!=-1){check(p[v]>=0 && p[v]<n && p[v]!=v);++count[p[v]];}
    for(int v=0;v<n;++v)if(!count[v])leaves.push_back(v);
    using I=std::int64_t;std::vector<I> value(balance.begin(),balance.end());I score=0;std::vector<int> first,last;
    for(std::size_t i=0;i<leaves.size();++i){int v=leaves[i],u=p[v];I x=value[v];
        if((x>0 && score>std::numeric_limits<I>::max()-x) || (x<0 && score<std::numeric_limits<I>::min()-x))throw std::overflow_error("total parent credits");
        score+=x;if(x>=0){first.push_back(v);if(u>=0)value[u]+=x;}else last.push_back(v);
        if(u>=0 && --count[u]==0)leaves.push_back(u);}
    check(leaves.size()==p.size());first.insert(first.end(),last.rbegin(),last.rend());return {score,std::move(first)};
}
} // namespace eez::daily
