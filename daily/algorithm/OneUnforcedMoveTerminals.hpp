#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnforcedMoveTerminals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnforcedMoveTerminals.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <utility>

namespace eez::daily {
struct OneUnforcedMoveTerminals {
    static std::vector<int> possible(const std::vector<int>& next,const std::vector<std::pair<int,int>>& extra,int s){
        int n=transport_detail::size(next.size());auto legal=[n](int v){return 0<=v&&v<n;};
        transport_detail::check(legal(s));for(int v:next)transport_detail::check(v==-1||legal(v));
        std::vector<std::vector<int>> g(n);for(auto [a,b]:extra){transport_detail::check(legal(a)&&legal(b));g[a].push_back(b);}
        std::vector<std::array<bool,2>> seen(n);std::vector<std::pair<int,int>> q;
        auto put=[&](int v,int u){if(!seen[v][u]){seen[v][u]=true;q.emplace_back(v,u);}};put(s,0);
        for(std::size_t i=0;i<q.size();++i){auto [v,u]=q[i];if(next[v]>=0)put(next[v],u);if(!u)for(int w:g[v])put(w,1);}
        std::vector<int> out;for(int v=0;v<n;++v)if(next[v]<0&&(seen[v][0]||seen[v][1]))out.push_back(v);return out;
    }
};
} // namespace eez::daily
