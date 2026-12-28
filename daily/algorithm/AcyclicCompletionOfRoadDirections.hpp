#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AcyclicCompletionOfRoadDirections.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AcyclicCompletionOfRoadDirections.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct AcyclicCompletionOfRoadDirections {
    struct Road{int from,to;bool fixed;};
    static std::optional<std::vector<std::pair<int,int>>> orient(int n,const std::vector<Road>& roads) {
        using namespace transport_detail;check(n>=0);size(roads.size());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);
        bool loop=false;for(auto [u,v,fixed]:roads){check(u>=0&&u<n&&v>=0&&v<n);loop|=u==v;if(fixed){g[u].push_back(v);++deg[v];}}
        if(loop)return std::nullopt;
        std::vector<int>q,pos(n);for(int u=0;u<n;++u)if(!deg[u])q.push_back(u);
        for(std::size_t i=0;i<q.size();++i){int u=q[i];pos[u]=static_cast<int>(i);for(int v:g[u])if(!--deg[v])q.push_back(v);}
        if(size(q.size())!=n)return std::nullopt;
        std::vector<std::pair<int,int>>out;for(auto [u,v,fixed]:roads){if(!fixed&&pos[u]>pos[v])std::swap(u,v);out.emplace_back(u,v);}return out;
    }
};
} // namespace eez::daily
