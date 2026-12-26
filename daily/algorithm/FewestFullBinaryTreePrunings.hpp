#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewestFullBinaryTreePrunings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FewestFullBinaryTreePrunings.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <utility>

namespace eez::daily {
struct FullBinaryPruningPlan{int removed,root;std::vector<int> kept;};
inline FullBinaryPruningPlan fewest_full_binary_tree_prunings(const std::vector<int>& p){
    using namespace transport_detail;Tree t(p);using P=std::pair<int,int>;
    std::vector<std::array<P,3>> best(t.n);std::vector<int> down(t.n,1),up(t.n,1);
    auto push=[](auto& top,P x){for(auto& y:top)if(x.first>y.first)std::swap(x,y);};
    auto choice=[](const auto& a,int avoid){std::array<P,2> pair{};int j=0;for(auto entry:a)if(entry.first && entry.second!=avoid && j<2)pair[j++]=entry;return pair;};
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int u:t.child[v])push(best[v],{down[u],u});
        if(best[v][1].first)down[v]+=best[v][0].first+best[v][1].first;}
    int root=t.root,num=0;
    for(int v:t.order){if(v!=t.root)push(best[v],{up[v],p[v]});auto opt=choice(best[v],-1);int save=1+(opt[1].first?opt[0].first+opt[1].first:0);
        if(save>num){num=save;root=v;}
        for(int u:t.child[v]){auto c=choice(best[v],u);if(c[1].first)up[u]+=c[0].first+c[1].first;}}
    FullBinaryPruningPlan out{t.n-num,root,{}};std::vector<P> q{{root,-1}};
    for(std::size_t i=0;i<q.size();++i){auto[v,prev]=q[i];out.kept.push_back(v);auto c=choice(best[v],prev);
        if(c[1].first){q.emplace_back(c[0].second,v);q.emplace_back(c[1].second,v);}}
    return out;
}
} // namespace eez::daily
