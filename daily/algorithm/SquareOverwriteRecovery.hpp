#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareOverwriteRecovery.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareOverwriteRecovery.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct SquareStroke {int r,c;std::int32_t color;};
// From zero, repaint any 2x2 square with a positive literal; zero is not paintable.
inline std::optional<std::vector<SquareStroke>> square_overwrite_recovery(const Matrix& q){
    auto [h,w]=detail::shape(q); Matrix left=q;
    for(auto const& row:q)for(auto c:row)if(c<0)throw std::invalid_argument("negative paint");
    std::vector<SquareStroke> out; std::queue<Cell> todo;
    auto offer=[&](int i,int j){if(i>=0&&j>=0&&i<h-1&&j<w-1) todo.push({i,j});};
    for(int i=0;i<h-1;++i)for(int j=0;j<w-1;++j)offer(i,j);
    while(!todo.empty()){
        auto [i,j]=todo.front();todo.pop();std::int32_t c=-1;bool ok=true;
        for(int r=i;r<=i+1;++r)for(int s=j;s<=j+1;++s){auto v=left[r][s];if(v==0||(v>0&&c>0&&c!=v))ok=false;if(v>0)c=v;}
        if(!ok||c<0)continue;
        out.push_back({i,j,c});for(int r=i;r<=i+1;++r)for(int s=j;s<=j+1;++s)left[r][s]=-1;
        for(int r=i-1;r<=i+1;++r)for(int s=j-1;s<=j+1;++s)offer(r,s);
    }
    for(auto const& row:left)for(auto v:row)if(v>0)return {};
    std::reverse(out.begin(),out.end());return out;
}
}
