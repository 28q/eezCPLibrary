#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDistanceConvolution.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceConvolution.hpp.html

#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Coefficient d is the sum of a[u]*b[v] over ordered pairs at distance d.
// The callback computes the ordered bilinear convolution of its spans.
template<class T,class Convolution,class Add=std::plus<T>,class Sub=std::minus<T>>
std::vector<T> tree_distance_convolution(
    std::span<const std::pair<int,int>> edges,std::span<const T> a,
    std::span<const T> b,T zero,Convolution convolution,Add add={},Sub sub={}) {
    if(a.size()!=b.size() || edges.size()!=(a.empty()?0:a.size()-1))
        throw std::invalid_argument("invalid tree distance convolution sizes");
    if(a.size()>=std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("tree distance convolution too large");
    const int n=int(a.size());
    if(!n) return {};

    std::vector<std::vector<int>> graph(n);
    for(auto [u,v]:edges) {
        if(u<0 || u>=n || v<0 || v>=n || u==v)
            throw std::invalid_argument("invalid tree edge");
        graph[u].push_back(v); graph[v].push_back(u);
    }
    {
        std::vector<bool> seen(n);
        std::vector<int> queue{0};
        seen[0]=true;
        for(std::size_t i=0;i<queue.size();++i) for(int v:graph[queue[i]])
            if(!seen[v]) {seen[v]=true;queue.push_back(v);}
        if(int(queue.size())!=n) throw std::invalid_argument("tree disconnected");
    }

    std::vector<T> answer(n,zero);
    std::vector<bool> removed(n);
    std::vector<int> todo{0},order,parent(n),size(n);
    struct Visit { int v,parent,depth; };
    std::vector<Visit> stack;
    std::vector<T> all_a,all_b,branch_a,branch_b;
    auto append=[&](std::vector<T>& x,std::vector<T>& y,int d,int v) {
        if(int(x.size())<=d) {x.resize(d+1,zero); y.resize(d+1,zero);}
        x[d]=add(x[d],a[v]); y[d]=add(y[d],b[v]);
    };
    auto fold=[&](const std::vector<T>& x,const std::vector<T>& y,
                  std::size_t offset,bool subtract) {
        auto c=convolution(std::span<const T>(x),std::span<const T>(y));
        if(c.size()!=x.size()+y.size()-1)
            throw std::length_error("invalid distance convolution length");
        for(std::size_t i=0;i<c.size() && i+offset<answer.size();++i) {
            auto& cell=answer[i+offset];
            cell=subtract?sub(cell,c[i]):add(cell,c[i]);
        }
    };
    while(!todo.empty()) {
        int root=todo.back();
        todo.pop_back();
        parent[root]=-1;
        order.clear(); order.push_back(root);
        for(std::size_t i=0;i<order.size();++i) {
            int u=order[i];
            for(int v:graph[u]) if(!removed[v] && v!=parent[u]) {
                parent[v]=u;
                order.push_back(v);
            }
        }
        const int total=int(order.size());
        int c=root;
        for(int i=total;i-- > 0;) {
            int u=order[i], largest=0;
            size[u]=1;
            for(int v:graph[u]) if(!removed[v] && v!=parent[u]) {
                size[u]+=size[v];
                largest=std::max(largest,size[v]);
            }
            if(std::max(largest,total-size[u])<=total/2) c=u;
        }
        removed[c]=true;
        all_a.assign(1,a[c]); all_b.assign(1,b[c]);
        for(int v:graph[c]) if(!removed[v]) {
            todo.push_back(v);
            branch_a.clear(); branch_b.clear();
            stack.clear(); stack.push_back({v,c,1});
            while(!stack.empty()) {
                auto [u,p,d]=stack.back(); stack.pop_back();
                append(all_a,all_b,d,u);
                append(branch_a,branch_b,d-1,u);
                for(int w:graph[u]) if(!removed[w] && w!=p) stack.push_back({w,u,d+1});
            }
            fold(branch_a,branch_b,2,true);
        }
        fold(all_a,all_b,0,false);
    }
    return answer;
}

} // namespace eez::daily
