#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathLift.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Binary lifting with an independently labelled value in each edge direction.
template<class T,class Op>
class TreePathLift {
public:
    struct Edge { int a,b; T a_to_b,b_to_a; };

private:
    T one_;
    Op op_;
    std::vector<int> component_,depth_;
    std::vector<std::vector<int>> up_;
    std::vector<std::vector<T>> asc_,desc_;

    void check(int v) const {
        if (v<0 || std::size_t(v)>=depth_.size()) throw std::out_of_range("tree lifting vertex");
    }

public:
    TreePathLift(int n,std::span<const Edge> edges,T one,Op op,std::span<const int> preferred_roots={})
        :one_(std::move(one)),op_(std::move(op)) {
        using Id=std::size_t;
        if (n<0) throw std::invalid_argument("negative forest size");
        const auto levels=std::max(1,int(std::bit_width(static_cast<unsigned>(n))));
        component_.assign(n,-1); depth_.assign(n,0);
        up_.assign(levels,std::vector<int>(n));
        asc_.assign(levels,std::vector<T>(n,one_));
        desc_.assign(levels,std::vector<T>(n,one_));
        std::vector<std::vector<Id>> adj(n);
        for (Id i=0;i<edges.size();++i) {
            int a=edges[i].a,b=edges[i].b;
            check(a); check(b);
            adj[a].push_back(i); adj[b].push_back(i);
        }
        std::vector<Id> incoming(n,edges.size());
        std::vector<int> queue;
        const auto visit=[&](int root) {
            if (component_[root]!=-1) return;
            queue.clear(); queue.push_back(root);
            component_[root]=up_[0][root]=root;
            for (Id i=0;i<queue.size();++i) {
                int u=queue[i];
                for (Id j:adj[u]) {
                    if (j==incoming[u]) continue;
                    const auto& e=edges[j];
                    bool forward=e.a==u;
                    int v=forward ? e.b:e.a;
                    if (component_[v]!=-1) throw std::invalid_argument("tree lifting input is not a forest");
                    component_[v]=root; up_[0][v]=u; depth_[v]=depth_[u]+1;
                    asc_[0][v]=forward ? e.b_to_a:e.a_to_b;
                    desc_[0][v]=forward ? e.a_to_b:e.b_to_a;
                    incoming[v]=j;
                    queue.push_back(v);
                }
            }
        };
        for (int root:preferred_roots) { check(root); visit(root); }
        for (int root=0;root<n;++root) visit(root);
        for (int k=1;k<levels;++k) for (int v=0;v<n;++v) {
            int middle=up_[k-1][v];
            up_[k][v]=up_[k-1][middle];
            asc_[k][v]=op_(asc_[k-1][v],asc_[k-1][middle]);
            desc_[k][v]=op_(desc_[k-1][middle],desc_[k-1][v]);
        }
    }

    int depth(int v) const { check(v); return depth_[v]; }
    int root(int v) const { check(v); return component_[v]; }
    int ancestor(int v,int k) const {
        check(v);
        if (k<0) throw std::invalid_argument("negative tree ancestor distance");
        if (k>depth_[v]) return -1;
        for (int i=0;k;++i,k>>=1) if (k&1) v=up_[i][v];
        return v;
    }
    int lca(int a,int b) const {
        check(a); check(b);
        if (component_[a]!=component_[b]) return -1;
        if (depth_[a]<depth_[b]) std::swap(a,b);
        a=ancestor(a,depth_[a]-depth_[b]);
        if (a==b) return a;
        for (int k=int(up_.size());k-->0;) if (up_[k][a]!=up_[k][b]) {
            a=up_[k][a]; b=up_[k][b];
        }
        return up_[0][a];
    }
    int kth_on_path(int a,int b,int k) const {
        if (k<0) throw std::invalid_argument("negative path position");
        int w=lca(a,b);
        if (w<0) return -1;
        int x=depth_[a]-depth_[w],y=depth_[b]-depth_[w];
        if (k>x+y) return -1;
        return k<=x ? ancestor(a,k):ancestor(b,x+y-k);
    }
    std::optional<T> fold_up(int v,int k) const {
        check(v);
        if (k<0) throw std::invalid_argument("negative tree ancestor distance");
        if (k>depth_[v]) return std::nullopt;
        T acc=one_;
        for (int i=0;k;++i,k>>=1) if (k&1) { acc=op_(acc,asc_[i][v]); v=up_[i][v]; }
        return acc;
    }
    std::optional<T> fold(int a,int b) const {
        int w=lca(a,b);
        if (w<0) return std::nullopt;
        T left=*fold_up(a,depth_[a]-depth_[w]),right=one_;
        for (int i=0,k=depth_[b]-depth_[w];k;++i,k>>=1) if (k&1) {
            right=op_(desc_[i][b],right); b=up_[i][b];
        }
        return op_(left,right);
    }
};

} // namespace eez::daily
