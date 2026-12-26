// https://28q.github.io/eezCPLibrary/daily/algorithm/LetterTeleportRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LetterTeleportRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline int letter_teleport_route(const Bits& g,Cell start,Cell goal){
    auto [h,w]=detail::shape(g);std::array<std::vector<int>,26> group;
    auto at=[&](Cell p){if(p.r<0||p.r>=h||p.c<0||p.c>=w||g[p.r][p.c]=='#')throw std::invalid_argument("endpoint");return p.r*w+p.c;};
    int s=at(start),t=at(goal);
    for(int r=0;r<h;++r)for(int c=0;c<w;++c){
        char ch=g[r][c];if(ch>='a'&&ch<='z')group[ch-'a'].push_back(r*w+c);
        else if(ch!='#'&&ch!='.')throw std::invalid_argument("invalid floor");
    }
    std::vector<int> dist(h*w,-1),q(1,s);dist[s]=0;
    for(std::size_t i=0;i<q.size();++i){
        int v=q[i],r=v/w,c=v%w;if(v==t)break;
        auto relax=[&](int u){if(dist[u]<0){dist[u]=dist[v]+1;q.push_back(u);}};
        for(int d=0;d<4;++d){int a=r+detail::dr[d],b=c+detail::dc[d];if(a>=0&&a<h&&b>=0&&b<w&&g[a][b]!='#')relax(a*w+b);}
        char ch=g[r][c];if(ch>='a'&&ch<='z'){auto& k=group[ch-'a'];for(int u:k)relax(u);k.clear();}
    }
    return dist[t];
}
} // namespace eez::daily::board
