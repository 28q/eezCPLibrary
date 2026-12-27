#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestRootRankByLeafPermutation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestRootRankByLeafPermutation.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::pair<int,std::vector<int>> largest_root_rank_by_leaf_permutation(const std::vector<int>& p,const std::vector<int>& is_max){
    using namespace transport_detail;Tree t(p);check(p.size()==is_max.size());bits(is_max);std::vector<int> need(t.n),child(t.n,-1),rank(t.n);int leaves=0;
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.child[v].empty()){need[v]=1;++leaves;continue;}
        if(is_max[v]){int c=t.child[v][0];for(int u:t.child[v])if(need[u]<need[c])c=u;child[v]=c;need[v]=need[c];}
        else for(int u:t.child[v])need[v]+=need[u];}
    int high=leaves,low=1;std::vector<int> st{t.root};while(!st.empty()){int v=st.back();st.pop_back();if(t.child[v].empty())rank[v]=high--;
        else if(is_max[v])st.push_back(child[v]);else for(int u:t.child[v])st.push_back(u);}
    for(int v=0;v<t.n;++v)if(t.child[v].empty() && !rank[v])rank[v]=low++;
    return {leaves-need[t.root]+1,std::move(rank)};
}
} // namespace eez::daily
