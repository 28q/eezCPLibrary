// https://28q.github.io/eezCPLibrary/daily/algorithm/WatcherShadowRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WatcherShadowRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <string_view>
namespace eez::daily::board {
inline int watcher_shadow_route(const Bits& g){
    auto [h,w]=detail::shape(g);if(!h||!w)throw std::invalid_argument("empty");
    std::vector<char> bad(h*w);
    int s=-1,t=-1;
    constexpr char arrows[]="^>v<";
    for(int r=0;r<h;++r)for(int c=0;c<w;++c){
        char ch=g[r][c];int p=r*w+c;
        if(ch=='S'||ch=='G'){
            int& dst=ch=='S'?s:t;if(dst!=-1)throw std::invalid_argument("duplicate endpoint");dst=p;
        }else if(ch=='#'||std::string_view(arrows).find(ch)!=std::string_view::npos)bad[p]=1;
        else if(ch!='.')throw std::invalid_argument("invalid tile");
    }
    if(s<0||t<0)throw std::invalid_argument("missing endpoints");
    for(int d=0;d<4;++d){
        int lines=d%2?h:w,len=d%2?w:h;
        for(int a=0;a<lines;++a){
            bool seen=false;
            for(int k=0;k<len;++k){
                int b=(d==0||d==3)?len-1-k:k,r=d%2?a:b,c=d%2?b:a;char ch=g[r][c];
                if(ch=='#'||std::string_view(arrows).find(ch)!=std::string_view::npos)seen=ch==arrows[d];
                else if(seen)bad[r*w+c]=1;
            }
        }
    }
    if(bad[s]||bad[t])return -1;
    std::vector<int> dist(h*w,-1),q(1,s);dist[s]=0;
    for(std::size_t j=0;j<q.size();++j){
        int v=q[j];if(v==t)break;
        for(int d=0;d<4;++d){
            int r=v/w+detail::dr[d],c=v%w+detail::dc[d];
            if(r<0||r>=h||c<0||c>=w)continue;
            int u=r*w+c;if(!bad[u]&&dist[u]<0){dist[u]=dist[v]+1;q.push_back(u);}
        }
    }
    return dist[t];
}
} // namespace eez::daily::board
