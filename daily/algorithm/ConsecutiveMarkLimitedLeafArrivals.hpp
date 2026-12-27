#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::vector<int> consecutive_mark_limited_leaf_arrivals(const std::vector<int>& p,const std::vector<int>& marked,std::uint32_t limit){
    using namespace transport_detail;Tree t(p);check(marked.size()==p.size());bits(marked);std::vector<int> result;
    std::vector<std::pair<int,std::uint32_t>> st{{t.root,0}};while(!st.empty()){auto[v,last]=st.back();st.pop_back();auto now=marked[v]?last+1:0;if(now>limit)continue;
        if(t.child[v].empty())result.push_back(v);
        for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)st.emplace_back(*it,now);}
    return result;
}
} // namespace eez::daily
