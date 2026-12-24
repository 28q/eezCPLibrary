#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleStampCoverage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleStampCoverage.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
// Paint 1 over any all-target-1 a-by-b rectangle. Overlap is permitted, never erase.
inline std::optional<std::vector<Cell>> rectangle_stamp_coverage(const Bits& p,const Bits& q,int a,int b){
    detail::positive(a,b);auto [h,w]=detail::bits(p);if(detail::bits(q)!=detail::Shape{h,w})return {};
    for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(p[i][j]=='1'&&q[i][j]=='0')return {};
    if(p==q)return std::vector<Cell>{};
    if(a>h||b>w)return {};
    using T=std::int64_t;using G=std::vector<std::vector<T>>;
    auto get=[](const G& v,int i,int j)->T{return i<0||j<0?0:v[i][j];};
    auto sum=[&](const G& v,int t,int l,int i,int j){return v[i][j]-get(v,t-1,j)-get(v,i,l-1)+get(v,t-1,l-1);};
    G zero(h,std::vector<T>(w)),valid=zero;std::vector<Cell> out;
    for(int i=0;i<h;++i){T z=0;for(int j=0;j<w;++j){z+=q[i][j]=='0';zero[i][j]=z+get(zero,i-1,j);}}
    for(int i=0;i<h;++i){T z=0;for(int j=0;j<w;++j){
        if(a<=h-i&&b<=w-j&&!sum(zero,i,j,i+a-1,j+b-1)){out.push_back({i,j});++z;}
        valid[i][j]=z+get(valid,i-1,j);
        if(p[i][j]!=q[i][j]&&!sum(valid,std::max(0,i-a+1),std::max(0,j-b+1),i,j))return {};
    }}
    return out;
}
}
