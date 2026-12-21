#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/PruferCode.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/PruferCode.hpp.html
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Vertices are 0 .. n-1. Trees with fewer than two vertices have no code here.
inline std::vector<int> encode_prufer(int n,std::span<const std::pair<int,int>> edges) {
    if (n<2 || edges.size()!=std::size_t(n-1)) throw std::invalid_argument("invalid Prufer tree size");
    std::vector<std::vector<int>> adj(n);
    std::vector<int> degree(n);
    for (auto [u,v]:edges) {
        if (u<0 || u>=n || v<0 || v>=n || u==v) throw std::invalid_argument("invalid Prufer tree edge");
        adj[u].push_back(v); adj[v].push_back(u);
        ++degree[u]; ++degree[v];
    }
    std::priority_queue<int,std::vector<int>,std::greater<int>> leaves;
    for (int u=0;u<n;++u) if (degree[u]==1) leaves.push(u);
    std::vector<int> code;
    code.reserve(n-2);
    for (int i=0;i<n-2;++i) {
        if (leaves.empty()) throw std::invalid_argument("Prufer input is not a tree");
        int u=leaves.top(); leaves.pop();
        degree[u]=0;
        for (int v:adj[u]) if (degree[v]>0) {
            code.push_back(v);
            if (--degree[v]==1) leaves.push(v);
            break;
        }
    }
    if (leaves.size()!=2) throw std::invalid_argument("Prufer input is not a tree");
    return code;
}

inline std::vector<std::pair<int,int>> decode_prufer(std::span<const int> code) {
    if (code.size()>std::size_t(std::numeric_limits<int>::max()-2))
        throw std::length_error("Prufer code too large");
    const int n=int(code.size())+2;
    std::vector<int> degree(n,1);
    for (int v:code) {
        if (v<0 || v>=n) throw std::out_of_range("invalid Prufer symbol");
        ++degree[v];
    }
    std::priority_queue<int,std::vector<int>,std::greater<int>> leaves;
    for (int u=0;u<n;++u) if (degree[u]==1) leaves.push(u);
    std::vector<std::pair<int,int>> edges;
    edges.reserve(n-1);
    for (int v:code) {
        int u=leaves.top(); leaves.pop();
        edges.emplace_back(u,v);
        if (--degree[v]==1) leaves.push(v);
    }
    int u=leaves.top(); leaves.pop();
    edges.emplace_back(u,leaves.top());
    return edges;
}

} // namespace eez::daily
