// https://28q.github.io/eezCPLibrary/daily/algorithm/DiamondWallErasure.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiamondWallErasure.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct DiamondBrush{Cell center;int radius;};
inline Bits diamond_wall_erasure(Bits g,const std::vector<DiamondBrush>& brushes){
    auto [h,w]=detail::shape(g);Matrix reach(h,std::vector<std::int32_t>(w,-1));
    for(auto [p,x]:brushes){if(p.r<0||p.r>=h||p.c<0||p.c>=w||x<0)throw std::invalid_argument("brush");reach[p.r][p.c]=std::max(reach[p.r][p.c],x);}
    for(auto& row:reach){for(int j=1;j<w;++j)row[j]=std::max(row[j],row[j-1]-1);for(int j=w-1;j>0;--j)row[j-1]=std::max(row[j-1],row[j]-1);}
    for(int j=0;j<w;++j){
        for(int i=1;i<h;++i)reach[i][j]=std::max(reach[i][j],reach[i-1][j]-1);
        for(int i=h-1;i>0;--i)reach[i-1][j]=std::max(reach[i-1][j],reach[i][j]-1);
    }
    for(int i=0;i<h;++i)for(int j=0;j<w;++j){if(g[i][j]!='.'&&g[i][j]!='#')throw std::invalid_argument("floor");if(reach[i][j]>=0)g[i][j]='.';}
    return g;
}
} // namespace eez::daily::board
