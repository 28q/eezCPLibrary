#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedDagShowplaceItinerary.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedDagShowplaceItinerary.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct BudgetedDagShowplaceItinerary {
    struct Arc{int u,v;std::uint32_t time;};struct Plan{std::uint64_t time;std::vector<int> stations;};
    static std::optional<Plan> best(int n,const std::vector<Arc>& arc,int s,int t,std::uint64_t budget,std::size_t max_cells=32000000) {
        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);size(arc.size());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);for(auto [u,v,w]:arc){(void)w;check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);++deg[v];}
        std::vector<int>q;for(int v=0;v<n;++v)if(!deg[v])q.push_back(v);for(std::size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(!--deg[u])q.push_back(u);check(size(q.size())==n);
        if(std::size_t(n)>max_cells/std::size_t(n))throw std::length_error("itinerary predecessor budget");
        std::vector<int>parent(std::size_t(n)*n,-1);constexpr U inf=std::numeric_limits<U>::max();std::vector<U>d(n,inf);d[s]=0;int best_k=s==t?0:-1;U time=0;
        for(int k=1;k<n;++k){std::vector<U>next(n,inf);bool reached=false;for(auto [u,v,w]:arc)if(d[u]!=inf&&d[u]+w<=budget&&d[u]+w<next[v]){
                next[v]=d[u]+w;parent[std::size_t(k)*n+v]=u;reached=true;}
            if(!reached)break;
            if(next[t]!=inf){best_k=k;time=next[t];}d.swap(next);}
        if(best_k<0)return std::nullopt;
        std::vector<int>path{t};for(int k=best_k;k>0;--k)path.push_back(parent[std::size_t(k)*n+path.back()]);std::reverse(path.begin(),path.end());return Plan{time,std::move(path)};
    }
};
} // namespace eez::daily
