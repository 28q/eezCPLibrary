#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/VirtualForest.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/VirtualForest.hpp.html
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>
#include "HeavyLightDecomposition.hpp"

namespace eez::daily {

struct VirtualForest {
    std::vector<int> vertices,parent,terminal_index,order;

    template<class Emit>
    void for_each_edge(Emit emit) const {
        for(int child:order)
            if(const int p=parent[child];p>=0)
                emit(p,child,vertices[p],vertices[child]);
    }
};

// The oracle uses one preorder and subtree end convention per component.
template<class Component,class Preorder,class SubtreeEnd,class LCA>
VirtualForest make_virtual_forest(int n,std::span<const int> terminals,
                                  std::span<const int> anchors,
                                  Component component,Preorder preorder,SubtreeEnd subtree_end,LCA lca) {
    if(n<0)throw std::invalid_argument("negative virtual forest size");
    using Key=std::tuple<int,int,int>; // component, preorder, original vertex
    const auto key=[&](int v) ->Key{
        if(v<0 || v>=n)throw std::out_of_range("virtual forest vertex");
        return {component(v),preorder(v),v};
    };
    std::vector<Key> nodes,roots;
    roots.reserve(anchors.size());
    for(int v:anchors)roots.push_back(key(v));
    const auto unique_sort=[](auto& a){
        std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());
    };
    unique_sort(roots);
    for(std::size_t i=1;i<roots.size();++i)
        if(std::get<0>(roots[i-1])==std::get<0>(roots[i]))
            throw std::invalid_argument("multiple reroot anchors in one component");
    if(terminals.size()>nodes.max_size()-roots.size())
        throw std::length_error("too many virtual terminals");
    nodes.reserve(terminals.size()+roots.size());
    for(int v:terminals)nodes.push_back(key(v));
    nodes.insert(nodes.end(),roots.begin(),roots.end());
    unique_sort(nodes);
    const auto count=nodes.size();
    for(std::size_t i=1;i<count;++i){
        const auto [p,pi,u]=nodes[i-1];
        const auto [q,qi,v]=nodes[i];
        if(p==q) {
            const auto a=key(lca(u,v));
            if(std::get<0>(a)!=p) throw std::invalid_argument("invalid virtual forest LCA");
            nodes.push_back(a);
        }
    }
    unique_sort(nodes);
    VirtualForest out;
    out.vertices.reserve(nodes.size());out.parent.reserve(nodes.size());out.order.reserve(nodes.size());
    std::vector<int> stack;
    std::size_t anchor=0;
    for(std::size_t l=0;l<nodes.size();){
        const auto group=std::get<0>(nodes[l]);
        const bool reroot=anchor<roots.size() && std::get<0>(roots[anchor])==group;
        std::size_t r=l;
        stack.clear();
        while(r<nodes.size() && std::get<0>(nodes[r])==group){
            const auto [c,pos,v]=nodes[r];
            while(!stack.empty() && subtree_end(out.vertices[stack.back()])<=pos)stack.pop_back();
            out.vertices.push_back(v);
            out.parent.push_back(stack.empty()?-1:stack.back());
            stack.push_back(int(r++));
        }
        if(!reroot) {
            for(auto i=l;i<r;++i)out.order.push_back(int(i));
        }else{
            const int root=int(std::lower_bound(nodes.begin()+l,nodes.begin()+r,roots[anchor++])-nodes.begin());
            // Reverse just the original root-to-anchor path, then traverse.
            int previous=-1;
            for(int v=root;v>=0;){
                const int next=out.parent[v];out.parent[v]=previous;previous=v;v=next;
            }
            std::vector<std::vector<int>> children(r-l);
            for(auto i=l;i<r;++i)if(out.parent[i]>=0)children[out.parent[i]-l].push_back(int(i));
            stack.clear();stack.push_back(root);
            while(!stack.empty()){
                const int x=stack.back();stack.pop_back();out.order.push_back(x);
                for(auto i=children[x-l].rbegin();i!=children[x-l].rend();++i)stack.push_back(*i);
            }
        }
        l=r;
    }
    out.terminal_index.reserve(terminals.size());
    for(int v:terminals)
        out.terminal_index.push_back(int(std::lower_bound(nodes.begin(),nodes.end(),key(v))-nodes.begin()));
    return out;
}

inline VirtualForest make_virtual_forest(const HeavyLightDecomposition& hld,
                                         std::span<const int> terminals,
                                         std::span<const int> anchors={}) {
    return make_virtual_forest(hld.size(),terminals,anchors,[](int){return 0;},
        [&](int v){return hld.position(v);},[&](int v){return hld.subtree(v).second;},
        [&](int u,int v){return hld.lca(u,v);});
}

} // namespace eez::daily
