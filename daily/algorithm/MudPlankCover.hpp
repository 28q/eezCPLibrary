#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MudPlankCover.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MudPlankCover.hpp.html
#include "detail/grid_operation_base.inc"
#include "../graph/BipartiteMatching.hpp"
namespace eez::daily::board {
struct MudPlank{Cell from,to;}; // inclusive endpoints
// Cover precisely all '1' cells by horizontal or vertical full segments. Crossings are allowed.
inline std::vector<MudPlank> mud_plank_cover(const Bits& mud){
    auto [h,w]=detail::bits(mud);std::vector<MudPlank> hr,vc;std::vector<int> horizontal(h*w,-1);
    for(int i=0;i<h;++i)for(int j=0;j<w;){if(mud[i][j]=='0'){++j;continue;}int k=j,id=static_cast<int>(hr.size());while(j<w&&mud[i][j]=='1')horizontal[i*w+j++]=id;hr.push_back({{i,k},{i,j-1}});}
    std::vector<std::pair<int,int>> e;for(int j=0;j<w;++j)for(int i=0;i<h;){if(mud[i][j]=='0'){++i;continue;}int k=i,id=static_cast<int>(vc.size());while(i<h&&mud[i][j]=='1'){e.emplace_back(horizontal[i*w+j],id);++i;}vc.push_back({{k,j},{i-1,j}});}
    auto m=eez::daily::bipartite_matching(static_cast<int>(hr.size()),static_cast<int>(vc.size()),e);std::vector<MudPlank> r;
    for(int i:m.left_cover)r.push_back(hr[i]);
    for(int j:m.right_cover)r.push_back(vc[j]);
    return r;
}
}
