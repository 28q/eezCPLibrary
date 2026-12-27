#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendantUpwardBudgetCoverage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendantUpwardBudgetCoverage.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::vector<int> descendant_upward_budget_coverage(const std::vector<int>& p,const std::vector<std::uint32_t>& length,const std::vector<std::uint64_t>& budget){
    using namespace transport_detail;Tree t(p);check(p.size()==length.size() && p.size()==budget.size());
    std::vector<int> path,ans(t.n);std::vector<U> dist(t.n),on_path;for(int v:t.order)if(v!=t.root)dist[v]=dist[p[v]]+length[v];
    std::vector<std::pair<int,bool>> st{{t.root,false}};while(!st.empty()){auto[v,out]=st.back();st.pop_back();if(out){on_path.pop_back();path.pop_back();continue;}
        if(!path.empty()){U threshold=dist[v]>budget[v]?dist[v]-budget[v]:0;auto it=std::lower_bound(on_path.begin(),on_path.end(),threshold);
            if(it!=on_path.end()){int top=path[static_cast<std::size_t>(it-on_path.begin())];++ans[p[v]];if(p[top]>=0)--ans[p[top]];}}
        path.push_back(v);on_path.push_back(dist[v]);st.emplace_back(v,true);for(int u:t.child[v])st.emplace_back(u,false);}
    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)ans[p[*it]]+=ans[*it];
    return ans;
}
} // namespace eez::daily
