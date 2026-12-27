#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DepthCappedSubtreeGrants.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DepthCappedSubtreeGrants.hpp.html
#include "detail/TransportTree.hpp"
#include <tuple>

namespace eez::daily {
struct DepthGrant{int source;std::uint32_t limit;std::int32_t amount;};
inline std::vector<std::int64_t> depth_capped_subtree_grants(const std::vector<int>& p,const std::vector<DepthGrant>& grants){
    using namespace transport_detail;Tree t(p);size(grants.size());using I=std::int64_t;
    std::vector<std::vector<std::pair<std::size_t,I>>> by(t.n);
    for(auto[v,h,x]:grants){check(v>=0 && v<t.n);auto until=std::min<U>(t.n,U(t.depth[v])+h+1);by[v].emplace_back(static_cast<std::size_t>(until),x);}
    std::vector<I> cancel(static_cast<std::size_t>(t.n)+1),ans(t.n);
    std::vector<std::tuple<int,I,bool>> st{{t.root,0,false}};
    while(!st.empty()){auto[v,base,out]=st.back();st.pop_back();if(out){for(auto[d,x]:by[v])cancel[d]+=x;continue;}
        I cur=base+cancel[t.depth[v]];for(auto[d,x]:by[v]){cur+=x;cancel[d]-=x;}
        ans[v]=cur;st.emplace_back(v,0,true);for(int u:t.child[v])st.emplace_back(u,cur,false);
    }return ans;
}
} // namespace eez::daily
