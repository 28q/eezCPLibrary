#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathOrderStatistics.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreePathOrderStatistics.hpp.html
#include "TreePathLift.hpp"
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Key,class Less=std::less<Key>>
class TreePathOrderStatistics {
    using Size=std::size_t;
    struct Unit { char operator()(char,char) const { return 0; } };
    using Lift=TreePathLift<char,Unit>;
    struct Node { Size left=0,right=0; int count=0; };
    std::vector<Key> keys_;
    [[no_unique_address]] Less less_;
    Lift tree_;
    std::vector<Node> nodes_{{}};
    std::vector<Size> version_;

    Size rank(const Key& value) const {
        return static_cast<Size>(std::lower_bound(keys_.begin(),keys_.end(),value,less_)-keys_.begin());
    }
    static int checked(Size n) {
        if (n>static_cast<Size>(std::numeric_limits<int>::max())) throw std::length_error("order-statistic forest size");
        return static_cast<int>(n);
    }
    static std::vector<typename Lift::Edge> lift_edges(std::span<const std::pair<int,int>> edges) {
        std::vector<typename Lift::Edge> out;
        out.reserve(edges.size());
        for (auto [u,v]:edges) out.push_back({u,v,0,0});
        return out;
    }
    Size insert(Size root,Size l,Size r,Size at) {
        Node value=nodes_[root];
        ++value.count;
        if (r-l>1) {
            const Size mid=l+(r-l)/2;
            if (at<mid) value.left=insert(value.left,l,mid,at);
            else value.right=insert(value.right,mid,r,at);
        }
        nodes_.push_back(value);
        return nodes_.size()-1;
    }
    struct Four { Size a,b,c,d; };
    std::optional<Four> roots(int u,int v) const {
        const int c=tree_.lca(u,v);
        if (c<0) return std::nullopt;
        const int p=tree_.ancestor(c,1);
        return Four{version_[u],version_[v],version_[c],p<0 ? 0 : version_[p]};
    }
    int count(Four f) const {
        return static_cast<int>((static_cast<long long>(nodes_[f.a].count)-nodes_[f.c].count)+
                                (static_cast<long long>(nodes_[f.b].count)-nodes_[f.d].count));
    }
    Four child(Four f,bool right) const {
        auto to=[&](Size p){ return right ? nodes_[p].right : nodes_[p].left; };
        return {to(f.a),to(f.b),to(f.c),to(f.d)};
    }
    int prefix(Four f,Size end) const {
        Size l=0,r=keys_.size();
        int ans=0;
        while (l<end && end<r) {
            const Size mid=l+(r-l)/2;
            if (end<=mid) { f=child(f,false); r=mid; }
            else { ans+=count(child(f,false)); f=child(f,true); l=mid; }
        }
        return ans+(l<end ? count(f) : 0);
    }
public:
    TreePathOrderStatistics(const std::vector<Key>& values,
                            std::span<const std::pair<int,int>> edges,Less less={})
        :keys_(values),less_(std::move(less)),tree_(checked(values.size()),lift_edges(edges),0,Unit{}),
         version_(values.size()) {
        std::stable_sort(keys_.begin(),keys_.end(),less_);
        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const Key& a,const Key& b){
            return !less_(a,b) && !less_(b,a);
        }),keys_.end());
        std::vector<std::vector<int>> g(values.size());
        for (auto [u,v]:edges) { g[u].push_back(v); g[v].push_back(u); }
        struct Job { int v,p; };
        std::vector<Job> todo;
        for (int v=0;v<static_cast<int>(values.size());++v) if (tree_.root(v)==v) todo.push_back({v,-1});
        for (Size i=0;i<todo.size();++i) {
            const auto [v,p]=todo[i];
            version_[v]=insert(p<0 ? 0 : version_[p],0,keys_.size(),rank(values[v]));
            for (int w:g[v]) if (w!=p) todo.push_back({w,v});
        }
    }
    int count_less(int u,int v,const Key& bound) const {
        const auto f=roots(u,v);
        return f ? prefix(*f,rank(bound)) : 0;
    }
    int count_between(int u,int v,const Key& low,const Key& high) const {
        if (less_(high,low)) throw std::invalid_argument("reversed key interval");
        const auto f=roots(u,v);
        return f ? prefix(*f,rank(high))-prefix(*f,rank(low)) : 0;
    }
    std::optional<Key> kth(int u,int v,int k) const {
        auto f=roots(u,v);
        if (!f || k<0 || k>=count(*f)) return std::nullopt;
        Size l=0,r=keys_.size();
        while (r-l>1) {
            const Size mid=l+(r-l)/2;
            const Four a=child(*f,false);
            const int c=count(a);
            if (k<c) { *f=a; r=mid; }
            else { k-=c; *f=child(*f,true); l=mid; }
        }
        return keys_[l];
    }
};
}  // namespace eez::daily
