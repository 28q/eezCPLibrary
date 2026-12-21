#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/HeavyLightDecomposition.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html

#include <array>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class HeavyLightDecomposition {
public:
    struct Segment { int l,r; bool reversed; };

private:
    std::vector<int> par,dep,sub,head,pos,vertex;
    void check(int v) const {
        if(v<0 || v>=size()) throw std::out_of_range("tree vertex");
    }

public:
    HeavyLightDecomposition(int n,std::span<const std::pair<int,int>> edges,int root=0) {
        if(n<0 || edges.size()!=(n==0?0:std::size_t(n-1)) ||
           root<0 || (n ? root>=n : root!=0))
            throw std::invalid_argument("invalid tree size or root");
        if(!n) return;
        std::vector<std::vector<int>> graph(n);
        for(auto [u,v]:edges) {
            if(u<0 || u>=n || v<0 || v>=n || u==v)
                throw std::invalid_argument("invalid tree edge");
            graph[u].push_back(v); graph[v].push_back(u);
        }
        par.assign(n,-2);
        dep.resize(n);
        par[root]=-1;
        std::vector<int> order{root};
        for(std::size_t i=0;i<order.size();++i) {
            int u=order[i];
            for(int v:graph[u]) if(v!=par[u]) {
                if(par[v]!=-2) throw std::invalid_argument("tree has a cycle");
                par[v]=u;
                dep[v]=dep[u]+1;
                order.push_back(v);
            }
        }
        if(int(order.size())!=n) throw std::invalid_argument("tree disconnected");
        sub.assign(n,1);
        std::vector<int> heavy(n,-1);
        for(int i=n;i-- > 0;) {
            int u=order[i],p=par[u];
            if(p==-1) continue;
            sub[p]+=sub[u];
            if(heavy[p]==-1 || sub[heavy[p]]<sub[u]) heavy[p]=u;
        }
        head.resize(n); pos.resize(n);
        vertex.reserve(n);
        std::vector<int> pending{root};
        while(!pending.empty()) {
            int h=pending.back();
            pending.pop_back();
            for(int u=h;u!=-1;u=heavy[u]) {
                head[u]=h;
                pos[u]=int(vertex.size());
                vertex.push_back(u);
                // LIFO: deeper light subtrees must precede higher siblings.
                for(int v:graph[u]) if(par[v]==u && v!=heavy[u]) pending.push_back(v);
            }
        }
    }

    int size() const { return int(vertex.size()); }
    int position(int v) const { check(v); return pos[v]; }
    int vertex_at(int i) const { return vertex.at(i); }
    int parent(int v) const { check(v); return par[v]; }
    int depth(int v) const { check(v); return dep[v]; }

    int lca(int u,int v) const {
        check(u); check(v);
        while(head[u]!=head[v]) {
            if(dep[head[u]]<dep[head[v]]) std::swap(u,v);
            u=par[head[u]];
        }
        return dep[u]<dep[v]?u:v;
    }
    // k = 0 gives v; -1 if the requested ancestor doesn't exist.
    int ancestor(int v,int k) const {
        check(v);
        if(k<0) throw std::out_of_range("negative ancestor level");
        if(k>dep[v]) return -1;
        while(k>dep[v]-dep[head[v]]) {
            k-=dep[v]-dep[head[v]]+1;
            v=par[head[v]];
        }
        return vertex[pos[v]-k];
    }
    // k = 0 gives u, -1 when beyond v along the directed path u -> v.
    int kth_on_path(int u,int v,int k) const {
        if(k<0) throw std::out_of_range("negative path index");
        const int a=lca(u,v),left=dep[u]-dep[a],right=dep[v]-dep[a];
        if(k>left+right) return -1;
        return k<=left ? ancestor(u,k) : ancestor(v,left+right-k);
    }
    std::pair<int,int> subtree(int v) const {
        check(v);
        return {pos[v],pos[v]+sub[v]};
    }

    // Emit disjoint pieces in u -> v order. If edges=true, each position
    // refers to the edge joining a vertex to its canonical parent.
    template<class Emit>
    void for_each_path(int u,int v,Emit emit,bool edges=false) const {
        check(u); check(v);
        std::array<Segment,std::numeric_limits<unsigned>::digits> tail;
        std::size_t count=0;
        while(head[u]!=head[v]) {
            if(dep[head[u]]>=dep[head[v]]) {
                emit(Segment{pos[head[u]],pos[u]+1,true});
                u=par[head[u]];
            } else {
                tail[count++]={pos[head[v]],pos[v]+1,false};
                v=par[head[v]];
            }
        }
        if(pos[u]<=pos[v]) {
            int l=pos[u]+int(edges);
            if(l<=pos[v]) emit(Segment{l,pos[v]+1,false});
        } else {
            int l=pos[v]+int(edges);
            if(l<=pos[u]) emit(Segment{l,pos[u]+1,true});
        }
        while(count) emit(tail[--count]);
    }

    // Emit at most two disjoint half-open intervals in canonical positions.
    template<class Emit>
    void for_each_rerooted_subtree(int v,int root,Emit emit) const {
        check(v); check(root);
        auto [l,r]=subtree(v);
        if(v==root) emit(0,size());
        else if(pos[root]<l || pos[root]>=r) emit(l,r);
        else {
            auto [a,b]=subtree(ancestor(root,dep[root]-dep[v]-1));
            if(a>0) emit(0,a);
            if(b<size()) emit(b,size());
        }
    }
};

} // namespace eez::daily
