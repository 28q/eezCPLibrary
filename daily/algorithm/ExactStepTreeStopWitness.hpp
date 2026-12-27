#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactStepTreeStopWitness.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactStepTreeStopWitness.hpp.html
#include "detail/TransportTreeHops.hpp"
#include <tuple>
#include <utility>

namespace eez::daily {
inline std::vector<int> exact_step_tree_stop_witness(const std::vector<int>& p,const std::vector<std::pair<int,std::uint32_t>>& queries){
    using namespace transport_detail;Tree t(p);int a=tree_hops(t,p,t.root).order.back(),b=tree_hops(t,p,a).order.back(),q=size(queries.size());
    std::vector<std::vector<int>> ask(t.n);for(int i=0;i<q;++i){int v=queries[i].first;check(v>=0 && v<t.n);ask[v].push_back(i);}std::vector<int> ans(q,-1);
    for(int start:{a,b}){std::vector<int> path;std::vector<std::tuple<int,int,bool>> st{{start,-1,false}};
        while(!st.empty()){auto[v,prev,exit]=st.back();st.pop_back();if(exit){path.pop_back();continue;}path.push_back(v);
            for(int i:ask[v])if(queries[i].second<path.size())ans[i]=path[path.size()-1-queries[i].second];
            st.emplace_back(v,prev,true);if(p[v]>=0 && p[v]!=prev)st.emplace_back(p[v],v,false);for(int u:t.child[v])if(u!=prev)st.emplace_back(u,v,false);}}
    return ans;
}
} // namespace eez::daily
