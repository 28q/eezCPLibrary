#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DominatorTree.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DominatorTree.hpp.html

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

namespace eez::daily {

// Immediate dominators in a directed graph. Root maps to itself;
// unreachable vertices map to -1. Vertices are indexed from zero.
inline std::vector<int> dominator_tree(const std::vector<std::vector<int>>& graph,
                                      int root) {
    assert(graph.size() < std::size_t(std::numeric_limits<int>::max()));
    const int n=int(graph.size());
    assert(0<=root && root<n);
    std::vector<int> number(n,0), vertex{0,root}, parent{0,0};
    number[root]=1;
    {
        std::vector<std::pair<int,std::size_t>> stack;
        stack.emplace_back(root,0);
        while (!stack.empty()) {
            auto& [v,i]=stack.back();
            if (i==graph[v].size()) { stack.pop_back(); continue; }
            const int u=graph[v][i++];
            assert(0<=u && u<n);
            if (number[u]) continue;
            number[u]=int(vertex.size());
            vertex.push_back(u);
            parent.push_back(number[v]);
            stack.emplace_back(u,0);
        }
    }
    const int size=int(vertex.size());
    std::vector<std::vector<int>> pred(size), bucket(size);
    for(int i=1;i<size;++i) for(int u:graph[vertex[i]])
        pred[number[u]].push_back(i); // every successor of a reachable vertex is reachable

    std::vector<int> semi(size),label(size),ancestor(size),idom(size),path;
    std::iota(semi.begin(),semi.end(),0);
    std::iota(label.begin(),label.end(),0);
    auto eval = [&](int v) {
        int x=v;
        path.clear();
        while (ancestor[ancestor[x]] != 0) {
            path.push_back(x);
            x=ancestor[x];
        }
        while (!path.empty()) {
            x=path.back();
            path.pop_back();
            int p=ancestor[x];
            if (semi[label[p]]<semi[label[x]]) label[x]=label[p];
            ancestor[x]=ancestor[p];
        }
        return label[v];
    };
    for (int v=size-1;v>1;--v) {
        for (int p : pred[v]) semi[v]=std::min(semi[v],semi[eval(p)]);
        bucket[semi[v]].push_back(v);
        int p=parent[v];
        ancestor[v]=p;
        for (int u : bucket[p]) {
            int a=eval(u);
            idom[u]=semi[a]<semi[u] ? a : p;
        }
        bucket[p].clear();
    }
    for (int v=2;v<size;++v)
        if (idom[v]!=semi[v]) idom[v]=idom[idom[v]];
    std::vector<int> result(n,-1);
    result[root]=root;
    for (int v=2;v<size;++v) result[vertex[v]]=vertex[idom[v]];
    return result;
}

} // namespace eez::daily
