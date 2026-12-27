#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeashedPairRequiredTreeTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeashedPairRequiredTreeTour.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::uint64_t> leashed_pair_required_tree_tour(const std::vector<int>& p,const std::vector<int>& first,const std::vector<int>& second,std::uint32_t d){
    using namespace transport_detail;Tree t(p);std::vector<std::array<bool,2>> original(t.n),need(t.n);
    int who=0;for(const auto* list:{&first,&second}){for(int v:*list){check(v>=0 && v<t.n);original[v][who]=true;}++who;}
    if(d==0){for(int v=0;v<t.n;++v)if(v!=t.root && (original[v][0]||original[v][1]))return std::nullopt;return 0;}
    need=original;std::vector<int> path;std::vector<std::pair<int,bool>> stack{{t.root,false}};
    while(!stack.empty()){auto[v,out]=stack.back();stack.pop_back();if(out){path.pop_back();continue;}path.push_back(v);
        auto h=static_cast<std::size_t>(t.depth[v]);int u=path[h>d?h-d:0];
        for(int i=0;i<2;++i)if(original[v][i])need[u][1-i]=true;
        stack.emplace_back(v,true);for(int w:t.child[v])stack.emplace_back(w,false);}
    U moves=0;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(p[v]<0)continue;
        for(int i=0;i<2;++i)if(need[v][i]){need[p[v]][i]=true;moves+=2;}}
    return moves;
}
} // namespace eez::daily
