#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicTwoHopTreeTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicTwoHopTreeTour.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct CyclicTwoHopTreeTour {
    static std::optional<std::vector<int>> tour(const std::vector<int>& p){
        transport_detail::Tree t(p);if(t.n<=2)return t.order;
        std::vector<std::vector<int>> g(t.n);for(int v:t.order)if(p[v]>=0){g[v].push_back(p[v]);g[p[v]].push_back(v);}
        int end=-1;for(int v:t.order)if(g[v].size()>1){int deg=0;for(int u:g[v])deg+=g[u].size()>1;
            if(deg>2)return std::nullopt;
            if(deg<2)end=v;}
        std::vector<int>a,b;for(int prev=-1,v=end,i=0;v!=-1;++i){auto& x=(i%2?b:a);auto& y=(i%2?a:b);
            x.push_back(v);int next=-1;for(int u:g[v]){if(g[u].size()==1)y.push_back(u);else if(u!=prev)next=u;}prev=v;v=next;}
        a.insert(a.end(),b.rbegin(),b.rend());return a;
    }
};
} // namespace eez::daily
