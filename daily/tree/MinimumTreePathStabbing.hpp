#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/MinimumTreePathStabbing.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/MinimumTreePathStabbing.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct TreePathStabbing {
    std::vector<int> vertices;
    std::vector<std::size_t> disjoint_paths;
};

inline TreePathStabbing minimum_tree_path_stabbing(int n,std::span<const std::pair<int,int>> edges,
                                                  std::span<const std::pair<int,int>> paths) {
    using Id=std::size_t;
    if(n<0 || n==std::numeric_limits<int>::max()) throw std::invalid_argument("invalid path-stabbing size");
    auto check=[&](int u){if(u<0||u>=n)throw std::out_of_range("path-stabbing vertex");};
    std::vector<std::vector<std::pair<int,Id>>> adj(n);
    for(Id i=0;i<edges.size();++i) {
        const auto [u,v]=edges[i];check(u);check(v);
        adj[u].emplace_back(v,i);adj[v].emplace_back(u,i);
    }
    std::vector<int> root(n,-1),parent(n),depth(n),tin(n),tout(n);
    std::vector<Id> incoming(n,edges.size());
    int timer=0;
    std::vector<std::pair<int,Id>> stack;
    for(int s=0;s<n;++s) if(root[s]==-1) {
        root[s]=parent[s]=s;tin[s]=timer++;stack.emplace_back(s,0);
        while(!stack.empty()) {
            auto& [u,i]=stack.back();
            if(i==adj[u].size()) { tout[u]=timer;stack.pop_back();continue; }
            const auto [v,e]=adj[u][i++];
            if(e==incoming[u]) continue;
            if(root[v]!=-1) throw std::invalid_argument("path stabbing requires a forest");
            root[v]=s;parent[v]=u;depth[v]=depth[u]+1;incoming[v]=e;tin[v]=timer++;
            stack.emplace_back(v,0);
        }
    }
    const unsigned height=std::bit_width(static_cast<unsigned>(n));
    std::vector<std::vector<int>> up(height,parent);
    for(unsigned k=1;k<height;++k) for(int u=0;u<n;++u) up[k][u]=up[k-1][up[k-1][u]];
    auto lca=[&](int a,int b) {
        if(depth[a]<depth[b]) std::swap(a,b);
        for(unsigned k=0,d=static_cast<unsigned>(depth[a]-depth[b]);d;++k,d>>=1)
            if(d&1U) a=up[k][a];
        if(a==b) return a;
        for(unsigned k=height;k-->0;) if(up[k][a]!=up[k][b]) {a=up[k][a];b=up[k][b];}
        return parent[a];
    };
    std::vector<int> tops(paths.size());
    std::vector<Id> order(paths.size());std::iota(order.begin(),order.end(),Id{0});
    for(Id i=0;i<paths.size();++i) {
        const auto [a,b]=paths[i];check(a);check(b);
        if(root[a]!=root[b]) throw std::invalid_argument("path endpoints in different trees");
        tops[i]=lca(a,b);
    }
    std::stable_sort(order.begin(),order.end(),[&](Id a,Id b){return depth[tops[a]]>depth[tops[b]];});
    // Mark each selected vertex's descendant interval. A point read counts marked ancestors.
    std::vector<int> bit(static_cast<Id>(n)+1);
    auto add=[&](Id p,int d){for(++p;p<bit.size();p+=p&-p) bit[p]+=d;};
    auto prefix=[&](int u) {
        std::int64_t ans=0;
        for(Id p=static_cast<Id>(tin[u])+1;p;p-=p&-p) ans+=bit[p];
        return ans;
    };
    TreePathStabbing result;
    for(Id i:order) {
        auto [a,b]=paths[i];
        const int z=tops[i];
        if(prefix(a)+prefix(b)==prefix(z)+(parent[z]==z?0:prefix(parent[z]))) {
            result.vertices.push_back(z);result.disjoint_paths.push_back(i);
            add(tin[z],1);add(tout[z],-1);
        }
    }
    return result;
}
}  // namespace eez::daily
