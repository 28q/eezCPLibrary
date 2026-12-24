#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeLayerPrinter.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeLayerPrinter.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct LayerStroke {std::int32_t color; int top,left,bottom,right;}; // half-open
// From all zero; each positive color is printed in ONE solid rectangle.
inline std::optional<std::vector<LayerStroke>> monochrome_layer_printer(const Matrix& q){
    auto [h,w]=detail::shape(q); std::map<std::int32_t,int> id; std::vector<LayerStroke> rect;
    for(int i=0;i<h;++i) for(int j=0;j<w;++j){
        const auto c=q[i][j];if(c<0)throw std::invalid_argument("negative paint");if(!c)continue;
        auto [it,is_new]=id.emplace(c,static_cast<int>(rect.size()));
        if(is_new) rect.push_back({c,i,j,i+1,j+1});
        else {auto& v=rect[it->second];v.left=std::min(v.left,j);v.bottom=i+1;v.right=std::max(v.right,j+1);}
    }
    int n=static_cast<int>(rect.size());std::vector<std::vector<int>> adj(n);std::vector<int> degree(n),last(n,-1);
    for(int a=0;a<n;++a){auto [c,t,l,b,r]=rect[a];for(int i=t;i<b;++i) for(int j=l;j<r;++j){
        if(!q[i][j]) return {};
        if(q[i][j]==c)continue;
        int v=id.at(q[i][j]);if(last[v]!=a){last[v]=a;adj[a].push_back(v);++degree[v];}
    }}
    std::queue<int> todo;for(int i=0;i<n;++i) if(!degree[i])todo.push(i);
    std::vector<LayerStroke> out;
    while(!todo.empty()){int u=todo.front();todo.pop();out.push_back(rect[u]);for(auto v:adj[u])if(!--degree[v])todo.push(v);}
    if(out.size()!=rect.size())return {};
    return out;
}
}
