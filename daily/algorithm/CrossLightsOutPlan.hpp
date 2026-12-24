#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossLightsOutPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CrossLightsOutPlan.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
enum class LightsVerdict { solved, impossible, width_limit };
struct LightsPlan {LightsVerdict verdict; std::vector<Cell> presses;};
// Standard plus (self and in-bounds orthogonal neighbours), no wrap or blocked cells.
inline LightsPlan cross_lights_out(const Bits& p,const Bits& q,int width_limit=18){
    if(width_limit<0||width_limit>24)throw std::invalid_argument("width_limit outside [0,24]");
    auto [H,W]=detail::bits(p);if(detail::bits(q)!=detail::Shape{H,W})return {LightsVerdict::impossible,{}};
    if(p==q)return {LightsVerdict::solved,{}};
    bool tr=W>H;int w=std::min(W,H),h=std::max(W,H);
    if(w>width_limit)return {LightsVerdict::width_limit,{}};
    using U=std::uint32_t; const U end=U(1)<<w, mask=end-1;
    std::vector<U> d(h);for(int i=0;i<h;++i)for(int j=0;j<w;++j){auto [r,c]=tr?Cell{j,i}:Cell{i,j};d[i]|=U(p[r][c]!=q[r][c])<<j;}
    auto next=[&](int i,U a,U b){return (d[i]^a^b^(b<<1)^(b>>1))&mask;};
    int best=std::numeric_limits<int>::max();U first=0;
    for(U s=0;s<end;++s){U a=0,b=s;int cost=0;for(int i=0;i<h;++i){cost+=std::popcount(b);U v=next(i,a,b);a=b;b=v;}if(!b&&cost<best){best=cost;first=s;}}
    if(best==std::numeric_limits<int>::max())return {LightsVerdict::impossible,{}};
    LightsPlan out{LightsVerdict::solved,{}};U a=0,b=first;
    for(int i=0;i<h;++i){for(int j=0;j<w;++j)if((b>>j)&1)out.presses.push_back(tr?Cell{j,i}:Cell{i,j});U v=next(i,a,b);a=b;b=v;}
    return out;
}
}
