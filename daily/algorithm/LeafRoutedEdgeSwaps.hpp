#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafRoutedEdgeSwaps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeafRoutedEdgeSwaps.hpp.html
#include "../data-structure/UnionFind.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// A capped-length witness for undirected edge swaps. Distinct occurrences of
// the same value are eligible; the chosen schedule is not necessarily shortest.
class LeafRoutedEdgeSwaps {
    using S=std::size_t;using U=std::uint64_t;
    std::vector<int> parent_,depth_;
    std::vector<S> edge_;
    std::vector<std::pair<int,int>> routes_; // one tree path per fixed leaf
    U count_=0,bound_=0;
    LeafRoutedEdgeSwaps()=default;

    // Call visit(child) for each successive edge (child,parent[child]) on a->b.
    template<class F> void walk(int a,int b,std::vector<int>& tail,F visit) const {
        tail.clear();
        while(depth_[a]>depth_[b]){visit(a);a=parent_[a];}
        while(depth_[b]>depth_[a]){tail.push_back(b);b=parent_[b];}
        while(a!=b){visit(a);a=parent_[a];tail.push_back(b);b=parent_[b];}
        for(auto it=tail.rbegin();it!=tail.rend();++it)visit(*it);
    }
public:
    U count() const {return count_;}
    U component_bound() const {return bound_;} // sum s(s-1)/2 over components
    // id is a zero-based index into the original edge span, even for multigraphs.
    template<class Emit> void for_each_edge(Emit emit) const {
        std::vector<int> tail;
        for(auto [a,b]:routes_) walk(a,b,tail,[&](int child){emit(edge_[child]);});
    }

    template<class Seq> static std::optional<LeafRoutedEdgeSwaps> build(
        const Seq& p,const Seq& q,std::span<const std::pair<int,int>> edges) {
        if(p.size()!=q.size())return std::nullopt;
        if(p.size()>static_cast<S>(std::numeric_limits<int>::max()))
            throw std::length_error("too many swap positions");
        const int n=static_cast<int>(p.size());
        UnionFind uf(static_cast<std::uint32_t>(n));
        std::vector<std::vector<std::pair<int,S>>> tree(n);
        for(S id=0;id<edges.size();++id){
            const auto [a,b]=edges[id];
            if(a<0 || a>=n || b<0 || b>=n)throw std::out_of_range("swap edge endpoint");
            if(uf.merge(a,b)){tree[a].emplace_back(b,id);tree[b].emplace_back(a,id);}
        }

        // Match target tokens inside each component without disturbing correct
        // positions just to choose another equal-valued occurrence.
        using Key=std::pair<int,typename Seq::value_type>;
        std::map<Key,std::vector<int>> spare;
        std::vector<int> target(n);
        for(int i=0;i<n;++i)if(p[i]!=q[i])spare[{uf.leader(i),p[i]}].push_back(i);
        for(int i=0;i<n;++i){
            if(p[i]==q[i]){target[i]=i;continue;}
            auto it=spare.find({uf.leader(i),q[i]});
            if(it==spare.end() || it->second.empty())return std::nullopt;
            target[i]=it->second.back();it->second.pop_back();
        }

        LeafRoutedEdgeSwaps out;
        out.parent_.assign(n,-2);out.depth_.resize(n);out.edge_.resize(n);
        std::vector<int> order;order.reserve(n);
        for(int root=0;root<n;++root)if(out.parent_[root]==-2){
            const S begin=order.size();
            order.push_back(root);out.parent_[root]=-1;
            for(S j=begin;j<order.size();++j){
                const int a=order[j];
                for(auto [b,id]:tree[a])if(b!=out.parent_[a]){
                    out.parent_[b]=a;out.depth_[b]=out.depth_[a]+1;out.edge_[b]=id;
                    order.push_back(b);
                }
            }
            const U s=order.size()-begin;out.bound_+=s*(s-1)/2;
        }

        std::vector<int> at(n),where,tail;
        std::iota(at.begin(),at.end(),0);where=at;
        for(auto it=order.rbegin();it!=order.rend();++it){
            const int leaf=*it,src=where[target[leaf]];
            if(src==leaf)continue;
            // Positions visited earlier have been peeled. The path connecting
            // two remaining positions stays in their remaining tree.
            out.routes_.emplace_back(src,leaf);
            out.walk(src,leaf,tail,[&](int a){
                const int b=out.parent_[a];std::swap(at[a],at[b]);
                where[at[a]]=a;where[at[b]]=b;++out.count_;
            });
        }
        return out;
    }
};

} // namespace eez::daily
