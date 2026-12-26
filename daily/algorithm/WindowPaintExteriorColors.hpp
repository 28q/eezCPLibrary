// https://28q.github.io/eezCPLibrary/daily/algorithm/WindowPaintExteriorColors.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowPaintExteriorColors.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline Matrix window_paint_exterior_colors(const Matrix& g,int kh,int kw){
    auto [h,w]=detail::shape(g);if(kh<1||kw<1||kh>h||kw>w)throw std::invalid_argument("bad window");
    std::map<std::int32_t,std::array<int,4>> boxes;
    for(int r=0;r<h;++r)for(int c=0;c<w;++c){
        auto [it,new_color]=boxes.try_emplace(g[r][c],std::array<int,4>{r,r,c,c});
        if(!new_color){auto& b=it->second;b[1]=r;b[2]=std::min(b[2],c);b[3]=std::max(b[3],c);}
    }
    int nr=h-kh+1,nc=w-kw+1;Matrix cover(nr,std::vector<std::int32_t>(nc));
    for(const auto& it:boxes){
        auto [a,b,c,d]=it.second;
        int r0=std::max(0,b-kh+1),r1=std::min(a+1,nr);
        int c0=std::max(0,d-kw+1),c1=std::min(c+1,nc);
        if(r0>=r1||c0>=c1)continue;
        ++cover[r0][c0];if(r1<nr)--cover[r1][c0];
        if(c1<nc)--cover[r0][c1];
        if(r1<nr&&c1<nc)++cover[r1][c1];
    }
    for(int i=0;i<nr;++i)for(int j=1;j<nc;++j)cover[i][j]+=cover[i][j-1];
    for(int i=1;i<nr;++i)for(int j=0;j<nc;++j)cover[i][j]+=cover[i-1][j];
    for(auto& row:cover)for(auto& x:row)x=static_cast<int>(boxes.size())-x;
    return cover;
}
} // namespace eez::daily::board
