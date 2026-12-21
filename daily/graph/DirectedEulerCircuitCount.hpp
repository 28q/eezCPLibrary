#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedEulerCircuitCount.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DirectedEulerCircuitCount.hpp.html
#include "arborescence_weights.hpp"
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

template<class F>
struct DirectedEulerCircuitCount {
    bool exists;
    F cyclic;
    std::vector<F> by_start;
};

// The edges are labelled by their input indices, including parallel edges and loops.
template<class F>
DirectedEulerCircuitCount<F> count_directed_euler_circuits(int n,std::span<const std::pair<int,int>> edges) {
    if(n<0) throw std::invalid_argument("negative directed Euler size");
    if(edges.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("too many directed Euler edges");
    std::vector<std::vector<int>> adj(n);
    std::vector<int> out(n),in(n),active(n,-1);
    for(auto [u,v]:edges) {
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("directed Euler edge endpoint");
        ++out[u];++in[v];adj[u].push_back(v);
    }
    DirectedEulerCircuitCount<F> result{false,F(0),std::vector<F>(n,F(0))};
    if(edges.empty()) return {true,F(1),std::vector<F>(n,F(1))};
    if(out!=in) return result;
    // For a balanced digraph, reaching the entire support implies strong connectivity.
    const int root=edges.front().first;
    std::vector<int> order{root};
    active[root]=0;
    for(std::size_t i=0;i<order.size();++i) for(int v:adj[order[i]]) if(active[v]<0) {
        active[v]=static_cast<int>(order.size());
        order.push_back(v);
    }
    for(int v=0;v<n;++v) if(out[v] && active[v]<0) return result;
    std::vector<std::tuple<int,int,F>> compact;
    compact.reserve(edges.size());
    for(auto [u,v]:edges) if(u!=v) compact.emplace_back(active[u],active[v],F(1));
    const auto tree=arborescence_weights(static_cast<int>(order.size()),compact);
    F factorial_product(1);
    for(int u:order) for(int k=2;k<out[u];++k) factorial_product*=F(k);
    result.exists=true;
    result.cyclic=tree[0]*factorial_product;
    for(int u:order) result.by_start[u]=result.cyclic*F(out[u]);
    return result;
}

}  // namespace eez::daily
