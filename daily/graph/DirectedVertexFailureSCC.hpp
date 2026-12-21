#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedVertexFailureSCC.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DirectedVertexFailureSCC.hpp.html
#include <bit>
#include <cstddef>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>
#include "DominatorTree.hpp"
#include "../tree/HeavyLightDecomposition.hpp"

namespace eez::daily {
class DirectedVertexFailureSCC {
    using Graph=std::vector<std::vector<int>>;
    struct DFS { std::vector<int> parent,order,tin,tout,finish; };
    static DFS dfs(const Graph& g) {
        const int n=int(g.size());
        DFS d{std::vector<int>(n,-1),{},std::vector<int>(n),std::vector<int>(n),{}};
        std::vector<std::pair<int,std::size_t>> stack;
        const auto enter=[&](int v,int p){
            d.parent[v]=p;d.tin[v]=int(d.order.size());d.order.push_back(v);stack.emplace_back(v,0);
        };
        for(int v=0;v<n;++v) if(d.parent[v]<0) {
            enter(v,v);
            while(!stack.empty()){
                auto& [u,k]=stack.back();
                if(k==g[u].size()){
                    d.tout[u]=int(d.order.size());d.finish.push_back(u);stack.pop_back();continue;
                }
                const int w=g[u][k++];
                if(d.parent[w]<0)enter(w,u);
            }
        }
        return d;
    }

    struct Nest {
        std::vector<int> tin,tout;
        std::vector<std::vector<int>> up;
        bool proper(int u,int v) const {return tin[u]<tin[v] && tin[v]<tout[u];}
        int highest(int f,int v) const {
            for(auto i=up.rbegin();i!=up.rend();++i)
                if(proper(f,(*i)[v]))v=(*i)[v];
            return v;
        }
    };
    struct Group { std::vector<int> vertices; Nest forward,reverse; };
    std::vector<Group> groups_;
    std::vector<int> group_,local_;

    static Nest build(const Graph& g) {
        const int n=int(g.size());
        const auto immediate=dominator_tree(g,0);
        Graph d(n);
        for(int v=1;v<n;++v)d[immediate[v]].push_back(v);
        auto dom=dfs(d);
        const auto tree=dfs(g);
        std::vector<std::pair<int,int>> tree_edges;
        for(int v=1;v<n;++v)tree_edges.emplace_back(tree.parent[v],v);
        const HeavyLightDecomposition lca(n,tree_edges);
        using S=std::size_t;
        constexpr S none=std::numeric_limits<S>::max();
        struct Arc {int from,to;S next;};
        std::vector<Arc> arcs;
        std::vector<S> buckets(n,none),incoming(n,none),tail(n,none);
        for(int u=0;u<n;++u)for(int v:g[u]) {
            const int a=lca.lca(u,v);
            const S id=arcs.size();
            arcs.push_back({u,v,buckets[a]});buckets[a]=id;
        }
        std::vector<int> parent(n),size(n,1),top(n);
        std::iota(parent.begin(),parent.end(),0);
        std::iota(top.begin(),top.end(),0);
        const auto find=[&](int x){
            while(x!=parent[x]){parent[x]=parent[parent[x]];x=parent[x];}
            return x;
        };
        std::vector<int> h(n,0);
        for(int u:tree.finish) {
            for(S i=buckets[u];i!=none;){
                const S next=arcs[i].next;
                const int b=find(arcs[i].to);
                arcs[i].next=incoming[b];incoming[b]=i;
                if(tail[b]==none)tail[b]=i;
                i=next;
            }
            int a=find(u);
            while(incoming[a]!=none) {
                const S i=incoming[a];
                incoming[a]=arcs[i].next;
                if(incoming[a]==none)tail[a]=none;
                int b=find(arcs[i].from);
                if(a==b)continue;
                h[top[b]]=u;
                if(size[a]<size[b])std::swap(a,b);
                parent[b]=a;size[a]+=size[b];top[a]=u;
                if(incoming[b]!=none){
                    if(incoming[a]==none)incoming[a]=incoming[b];
                    else arcs[tail[a]].next=incoming[b];
                    tail[a]=tail[b];
                }
            }
        }

        Nest nest{std::move(dom.tin),std::move(dom.tout),{}};
        nest.up.push_back(std::move(h));
        const int levels=std::bit_width(static_cast<unsigned>(n));
        for(int j=1;j<levels;++j){
            const auto& prev=nest.up.back();
            std::vector<int> next(n);
            for(int v=0;v<n;++v)next[v]=prev[prev[v]];
            nest.up.push_back(std::move(next));
        }
        return nest;
    }

    void check(int v) const {
        if(v<0 || std::size_t(v)>=group_.size())throw std::out_of_range("vertex failure SCC vertex ID");
    }
public:
    DirectedVertexFailureSCC(int n,std::span<const std::pair<int,int>> edges) {
        if(n<0)throw std::invalid_argument("negative vertex failure SCC size");
        if(n==std::numeric_limits<int>::max())throw std::length_error("vertex failure SCC too large");
        group_.assign(n,-1);local_.resize(n);
        Graph g(n),r(n);
        for(auto [u,v]:edges){check(u);check(v);g[u].push_back(v);r[v].push_back(u);}
        const auto order=dfs(g).finish;
        std::vector<int> todo;
        for(auto j=order.rbegin();j!=order.rend();++j) if(group_[*j]<0){
            const int id=int(groups_.size());
            auto& c=groups_.emplace_back();
            todo.push_back(*j);group_[*j]=id;
            while(!todo.empty()){
                const int u=todo.back();todo.pop_back();
                local_[u]=int(c.vertices.size());c.vertices.push_back(u);
                for(int v:r[u])if(group_[v]<0){group_[v]=id;todo.push_back(v);}
            }
        }
        for(int id=0;id<int(groups_.size());++id) {
            auto& c=groups_[id];
            const int k=int(c.vertices.size());
            if(k==1)continue;
            Graph a(k),b(k);
            for(int i=0;i<k;++i){
                for(int v:g[c.vertices[i]])if(group_[v]==id)a[i].push_back(local_[v]);
                for(int v:r[c.vertices[i]])if(group_[v]==id)b[i].push_back(local_[v]);
            }
            c.forward=build(a);c.reverse=build(b);
        }
    }
    int size() const {return int(group_.size());}
    int component_root(int v) const {check(v);return groups_[group_[v]].vertices[0];}
    int loop_parent(int v,bool reversed=false) const {
        check(v);
        const auto& c=groups_[group_[v]];
        if(c.vertices.size()==1)return v;
        return c.vertices[(reversed?c.reverse:c.forward).up[0][local_[v]]];
    }
    // Opaque per-failure component label; the failed vertex is labelled -1.
    int label_without(int v,int failed) const {
        check(v);check(failed);
        if(v==failed)return -1;
        const auto& c=groups_[group_[v]];
        if(group_[v]==group_[failed]){
            const int x=local_[v],f=local_[failed];
            if(c.forward.proper(f,x))return c.vertices[c.forward.highest(f,x)];
            if(c.reverse.proper(f,x))return c.vertices[c.reverse.highest(f,x)];
        }
        return c.vertices[0];
    }
    bool same_without(int u,int v,int failed) const {
        const int a=label_without(u,failed),b=label_without(v,failed);
        return a>=0 && a==b;
    }
};
} // namespace eez::daily
