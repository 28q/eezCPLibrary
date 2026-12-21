#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SpanningForestSensitivity.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/SpanningForestSensitivity.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>
#include "../tree/HeavyLightDecomposition.hpp"

namespace eez::daily {
class SpanningForestSensitivity {
public:
    using Wide=__int128_t;
    struct Edge{int u,v; std::int64_t weight;};
    // Relative to forest(); -1,-1 means retain it unchanged.
    struct Change{Wide cost; int add,remove;};
private:
    struct DSU {
        std::vector<int> parent,size,top;
        explicit DSU(int n):parent(n),size(n,1),top(n) {
            std::iota(parent.begin(),parent.end(),0);
            std::iota(top.begin(),top.end(),0);
        }
        int find(int v) {
            while(v!=parent[v]) {parent[v]=parent[parent[v]];v=parent[v];}
            return v;
        }
        bool merge(int a,int b) {
            a=find(a);b=find(b);
            if(a==b) return false;
            const int t=top[b];
            if(size[a]<size[b]) std::swap(a,b);
            parent[b]=a;size[a]+=size[b];top[a]=t;
            return true;
        }
    };
    struct Pair{int first=-1,second=-1;};
    std::vector<Edge> edges_;
    std::vector<int> forest_,replacement_,path_max_;
    std::vector<bool> selected_;
    Wide cost_=0;
    std::optional<Change> strict_;

    void check(int i) const {
        if(i<0 || std::size_t(i)>=edges_.size()) throw std::out_of_range("forest edge ID");
    }
    void offer(Pair& r,int e) const {
        if(e<0) return;
        const auto w=edges_[e].weight;
        if(r.first<0 || w>edges_[r.first].weight) {r.second=r.first;r.first=e;}
        else if(w==edges_[r.first].weight) r.first=std::min(r.first,e);
        else if(r.second<0 || w>edges_[r.second].weight) r.second=e;
        else if(w==edges_[r.second].weight) r.second=std::min(r.second,e);
    }
    Pair combine(Pair a,Pair b) const {offer(a,b.first);offer(a,b.second);return a;}
    static bool before(Change a,Change b) {
        return std::tie(a.cost,a.add,a.remove)<std::tie(b.cost,b.add,b.remove);
    }
    Change exchange(int a,int b) const {
        return {cost_+Wide(edges_[a].weight)-edges_[b].weight,a,b};
    }
public:
    SpanningForestSensitivity(int n,std::span<const Edge> edges) {
        if(n<0) throw std::invalid_argument("negative forest vertex count");
        if(n==std::numeric_limits<int>::max() ||
           edges.size()>std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("forest sensitivity graph too large");
        edges_.assign(edges.begin(),edges.end());
        const auto m=edges.size();
        replacement_.assign(m,-1);path_max_.assign(m,-1);selected_.assign(m,false);
        std::vector<int> ids(m);
        std::iota(ids.begin(),ids.end(),0);
        std::sort(ids.begin(),ids.end(),[&](int a,int b){
            return std::tie(edges[a].weight,a)<std::tie(edges[b].weight,b);
        });
        DSU dsu(n);
        std::vector<std::pair<int,int>> tree;
        tree.reserve(n);
        for(int e:ids) {
            const auto [u,v,w]=edges[e];
            if(u<0 || v<0 || u>=n || v>=n) throw std::out_of_range("forest endpoint");
            if(dsu.merge(u,v)) {
                selected_[e]=true;forest_.push_back(e);cost_+=w;tree.emplace_back(u,v);
            }
        }
        for(int v=0;v<n;++v) if(dsu.find(v)==v) tree.emplace_back(n,v);
        const HeavyLightDecomposition hld(n+1,tree,n);
        std::vector<int> incoming(n+1,-1);
        const std::size_t count=std::size_t(n)+1;
        if(count>std::vector<Pair>().max_size()/2) throw std::length_error("forest fold too large");
        std::vector<Pair> seg(2*count);
        for(int e:forest_) {
            const auto [u,v,w]=edges[e];
            const int child=hld.parent(u)==v?u:v;
            incoming[child]=e;
            seg[count+hld.position(child)].first=e;
        }
        for(std::size_t i=count;--i;) seg[i]=combine(seg[i*2],seg[i*2+1]);
        DSU skip(n+1);
        for(int e:ids) if(!selected_[e]) {
            const auto [u,v,w]=edges[e];
            if(u==v) continue;
            Pair path;
            hld.for_each_path(u,v,[&](auto s){
                for(std::size_t l=count+s.l,r=count+s.r;l<r;l/=2,r/=2) {
                    if(l%2) path=combine(path,seg[l++]);
                    if(r%2) path=combine(path,seg[--r]);
                }
            },true);
            path_max_[e]=path.first;
            const int lower=edges_[path.first].weight<w?path.first:path.second;
            if(lower>=0) {
                const auto c=exchange(e,lower);
                if(!strict_ || before(c,*strict_)) strict_=c;
            }
            const int stop=hld.lca(u,v), depth=hld.depth(stop);
            for(int x:{u,v}) {
                for(int a=skip.top[skip.find(x)];hld.depth(a)>depth;a=skip.top[skip.find(x)]) {
                    replacement_[incoming[a]]=e;
                    skip.merge(a,hld.parent(a));
                }
            }
        }
    }
    Wide cost() const {return cost_;}
    std::span<const int> forest() const {return forest_;}
    std::optional<Change> strict_second() const {return strict_;}
    std::optional<Change> forced(int e) const {
        check(e);
        if(selected_[e]) return Change{cost_,-1,-1};
        if(path_max_[e]<0) return std::nullopt;
        return exchange(e,path_max_[e]);
    }
    std::optional<Change> forbidden(int e) const {
        check(e);
        if(!selected_[e]) return Change{cost_,-1,-1};
        if(replacement_[e]<0) return std::nullopt;
        return exchange(replacement_[e],e);
    }
    Change reweighted(int e,std::int64_t w) const {
        auto a=forced(e),b=forbidden(e);
        if(!a) return *b;
        a->cost+=Wide(w)-edges_[e].weight;
        return !b || before(*a,*b)?*a:*b;
    }
};
} // namespace eez::daily
