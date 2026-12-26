#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AncestorReturnPasses.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AncestorReturnPasses.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include "../tree/HeavyLightDecomposition.hpp"
#include <numeric>

namespace eez::daily {
class AncestorReturnPasses{
    UnionFind ds_;HeavyLightDecomposition h_;std::vector<int>top_;
    static std::vector<std::pair<int,int>> edges(std::span<const int>p){using namespace transport_detail;int n=size(p.size());check(n>0&&p[0]==-1);
        std::vector<std::pair<int,int>>e;for(int i=1;i<n;++i){check(p[i]>=0&&p[i]<i);e.emplace_back(p[i],i);}return e;}
public:
    explicit AncestorReturnPasses(std::span<const int>p):ds_(transport_detail::size(p.size())),h_(transport_detail::size(p.size()),edges(p)),top_(p.size()){
        std::iota(top_.begin(),top_.end(),0);}
    int least(int v){transport_detail::check(v>=0&&v<h_.size());return top_[ds_.leader(v)];}
    void add_return(int v,int ancestor){auto [l,r]=h_.subtree(ancestor);int pos=h_.position(v);transport_detail::check(l<=pos&&pos<r);
        while(ds_.leader(v)!=ds_.leader(ancestor)){int u=least(v);int p=h_.parent(u);int highest=least(p);ds_.merge(u,p);top_[ds_.leader(u)]=highest;}}
};
} // namespace eez::daily
