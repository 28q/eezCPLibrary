#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformMonotonePathFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformMonotonePathFlips.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct UniformPathPlan{std::uint64_t cost;std::vector<int> rows,columns;std::vector<Cell> path;};
// Nonnegative 32-bit prices, minimum cost to make one right/down corner-to-corner path uniform.
inline std::optional<UniformPathPlan> uniform_monotone_path_flips(const Bits& p,const std::vector<std::uint32_t>& row,const std::vector<std::uint32_t>& col){
    auto [h,w]=detail::bits(p);
    if(row.size()!=static_cast<std::size_t>(h)||col.size()!=static_cast<std::size_t>(w))throw std::invalid_argument("price vector shape");
    if(!h||!w)return {};
    using U=std::uint64_t;const U inf=std::numeric_limits<U>::max();
    std::vector<std::array<U,4>> d(h*w,{inf,inf,inf,inf});
    std::vector<std::array<char,4>> par(h*w);
    for(int a=0;a<2;++a)for(int b=0;b<2;++b)d[0][2*a+b]=U(a)*row[0]+U(b)*col[0];
    for(int i=0;i<h;++i)for(int j=0;j<w;++j)for(int s=0;s<4;++s){int k=i*w+j;auto val=d[k][s];if(val==inf)continue;
        if(i+1<h){int t=s^(2*(p[i][j]!=p[i+1][j]));U v=val+U(t/2)*row[i+1];if(v<d[k+w][t]){d[k+w][t]=v;par[k+w][t]='D';}}
        if(j+1<w){int t=s^(p[i][j]!=p[i][j+1]);U v=val+U(t&1)*col[j+1];if(v<d[k+1][t]){d[k+1][t]=v;par[k+1][t]='R';}}
    }
    int s=static_cast<int>(std::min_element(d.back().begin(),d.back().end())-d.back().begin());UniformPathPlan out{d.back()[s],{},{},{}};
    for(int i=h-1,j=w-1;;){out.path.push_back({i,j});if(!i&&!j){if(s/2)out.rows.push_back(0);if(s&1)out.columns.push_back(0);break;}
        if(par[i*w+j][s]=='D'){if(s/2)out.rows.push_back(i);s^=2*(p[i][j]!=p[i-1][j]);--i;}
        else {if(s&1)out.columns.push_back(j);s^=(p[i][j]!=p[i][j-1]);--j;}}
    std::reverse(out.path.begin(),out.path.end());return out;
}
}
