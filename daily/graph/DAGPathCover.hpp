#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGPathCover.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DAGPathCover.hpp.html
#include "BipartiteMatching.hpp"
#include "TopologicalSort.hpp"
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct DAGPathCover {
    std::vector<std::vector<int>> paths;
    std::vector<int> path_of;
    // Chosen outgoing edge ID at each vertex, or -1 at path ends.
    std::vector<int> next_edge;
};

inline DAGPathCover minimum_dag_path_cover(int n,std::span<const std::pair<int,int>> edges) {
    if (n<0) throw std::invalid_argument("negative DAG size");
    std::vector<std::vector<int>> g(n);
    for (auto [u,v]:edges) {
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("path cover vertex");
        g[u].push_back(v);
    }
    if (!topological_sort(g).acyclic()) throw std::invalid_argument("path cover input is not a DAG");
    auto m=bipartite_matching(n,n,edges);
    DAGPathCover result{{},std::vector<int>(n),std::move(m.left_edge)};
    for (int u=0;u<n;++u) if (m.right_edge[u]==-1) {
        auto c=int(result.paths.size());
        auto& path=result.paths.emplace_back();
        for (int v=u;v!=-1;) {
            path.push_back(v); result.path_of[v]=c;
            int e=result.next_edge[v];
            v=e==-1 ? -1:edges[e].second;
        }
    }
    return result;
}

} // namespace eez::daily
