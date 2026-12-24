#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToroidalBoardShifts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ToroidalBoardShifts.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
// Each returned (r,c) means q[i][j]=p[(i+r)%H][(j+c)%W].
inline std::vector<Cell> toroidal_board_shifts(const Matrix& p,const Matrix& q){
    auto s=detail::shape(p);if(detail::shape(q)!=s)return {};
    auto [h,w]=s;if(!h||!w)return {{0,0}};
    bool tr=h>w;if(tr)std::swap(h,w);
    auto at=[&](const Matrix& g,int i,int j){return tr?g[j][i]:g[i][j];};std::vector<int> fail(w);
    auto same=[&](int a,int b){for(int i=0;i<h;++i)if(at(q,i,a)!=at(q,i,b))return false;return true;};
    for(int i=1,k=0;i<w;++i){while(k&&!same(i,k))k=fail[k-1];if(same(i,k))++k;fail[i]=k;}
    std::vector<Cell> out;
    for(int r=0;r<h;++r){auto eq=[&](int a,int b){for(int i=0;i<h;++i)if(at(p,i>=h-r?i-(h-r):i+r,a)!=at(q,i,b))return false;return true;};
        int k=0;for(std::int64_t t=0;t<2LL*w-1;++t){int a=static_cast<int>(t%w);
            while(k&&!eq(a,k))k=fail[k-1];
            if(eq(a,k))++k;
            if(k==w){int c=static_cast<int>(t+1-w);out.push_back(tr?Cell{c,r}:Cell{r,c});k=fail[k-1];}}}
    return out;
}
}
