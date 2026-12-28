#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedIdentifierTreeWitness.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedIdentifierTreeWitness.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <map>
#include <optional>

namespace eez::daily {
struct SharedIdentifierTreeWitness {
    struct Edge{int u,v;std::int64_t label;};
    static std::optional<std::vector<Edge>> build(const std::vector<std::vector<std::int64_t>>& labels){
        int n=transport_detail::size(labels.size());UnionFind uf(n);std::map<std::int64_t,int> owner;
        std::vector<Edge> r;
        for(int v=0;v<n;++v)for(auto x:labels[v]){
            auto [it,fresh]=owner.emplace(x,v);
            if(!fresh && uf.merge(it->second,v))r.push_back({it->second,v,x});
        }
        if(n && uf.component_count()!=1)return std::nullopt;
        return r;
    }
};
} // namespace eez::daily
