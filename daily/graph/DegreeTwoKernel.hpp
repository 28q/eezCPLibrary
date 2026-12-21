#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DegreeTwoKernel.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DegreeTwoKernel.hpp.html
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct KernelChainLocation { std::size_t chain,offset; };
struct DegreeTwoChain {
    int from,to; // kernel vertex IDs
    std::vector<int> vertices; // original vertices in traversal order
    std::vector<std::size_t> edges; // original edge IDs in the same order
};
struct DegreeTwoKernel {
    std::vector<int> kernel_to_original,original_to_kernel;
    std::vector<DegreeTwoChain> chains;
    std::vector<std::optional<KernelChainLocation>> suppressed_vertex;
    std::vector<KernelChainLocation> edge_location;
};

// Suppress every nonprotected degree-two vertex; loops contribute two to degree.
inline DegreeTwoKernel degree_two_kernel(int n,std::span<const std::pair<int,int>> edges,
                                         std::span<const int> protected_vertices = {}) {
    using Id = std::size_t;
    if (n < 0) throw std::invalid_argument("negative degree-two kernel size");
    auto check = [&](int v) {
        if (v < 0 || v >= n) throw std::out_of_range("degree-two kernel vertex");
    };
    std::vector<std::vector<Id>> graph(n);
    for (Id e = 0; e < edges.size(); ++e) {
        const auto [u,v] = edges[e];
        check(u); check(v);
        graph[u].push_back(e); graph[v].push_back(e);
    }
    std::vector<bool> protect(n),used(edges.size());
    for (int v : protected_vertices) { check(v); protect[v] = true; }
    DegreeTwoKernel result;
    result.original_to_kernel.assign(n,-1);
    result.suppressed_vertex.resize(n);
    result.edge_location.resize(edges.size());
    auto keep = [&](int v) {
        result.original_to_kernel[v] = static_cast<int>(result.kernel_to_original.size());
        result.kernel_to_original.push_back(v);
    };
    for (int v = 0; v < n; ++v)
        if (graph[v].size() != 2 || protect[v]) keep(v);
    auto walk = [&](int start,Id e) {
        const Id id = result.chains.size();
        DegreeTwoChain chain{result.original_to_kernel[start],-1,{start},{}};
        int v = start;
        for (;;) {
            used[e] = true;
            result.edge_location[e] = {id,chain.edges.size()};
            chain.edges.push_back(e);
            const auto [a,b] = edges[e];
            v = v == a ? b : a;
            chain.vertices.push_back(v);
            if (result.original_to_kernel[v] >= 0) {
                chain.to = result.original_to_kernel[v];
                break;
            }
            result.suppressed_vertex[v] = KernelChainLocation{id,chain.vertices.size()-1};
            e = graph[v][graph[v][0] == e];
        }
        result.chains.push_back(std::move(chain));
    };
    for (int u : result.kernel_to_original)
        for (Id e : graph[u]) if (!used[e]) walk(u,e);
    // A component made exclusively of unprotected degree-two vertices is
    // a cycle. Keep its smallest original vertex and emit one closed chain.
    for (int v = 0; v < n; ++v) if (result.original_to_kernel[v] < 0 && !used[graph[v][0]]) {
        keep(v);
        walk(v,graph[v][0]);
    }
    return result;
}

} // namespace eez::daily
