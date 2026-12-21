#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/ForestListEdgeColoring.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/ForestListEdgeColoring.hpp.html
#include "../graph/BipartiteMatching.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Each edge is assigned one of its listed colors; incident edges have distinct colors.
inline std::optional<std::vector<std::int64_t>> color_forest_edges_from_lists(
    int n,std::span<const std::pair<int,int>> edges,
    std::span<const std::vector<std::int64_t>> allowed) {
    using Id=std::size_t;
    using Color=std::int64_t;
    if(n<0 || edges.size()!=allowed.size()) throw std::invalid_argument("forest list coloring size");
    const Id nil=edges.size();
    std::vector<std::vector<Id>> adj(n),children(n);
    for(Id id=0;id<edges.size();++id) {
        const auto [u,v]=edges[id];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("forest list coloring endpoint");
        adj[u].push_back(id);adj[v].push_back(id);
    }
    std::vector<bool> seen(n);
    std::vector<int> order;
    std::vector<Id> incoming(n,nil);
    for(int s=0;s<n;++s) if(!seen[s]) {
        const Id start=order.size();
        order.push_back(s);seen[s]=true;
        for(Id j=start;j<order.size();++j) {
            const int u=order[j];
            for(Id id:adj[u]) if(id!=incoming[u]) {
                const auto [a,b]=edges[id];
                const int v=a==u?b:a;
                if(seen[v]) throw std::invalid_argument("list coloring requires a forest");
                seen[v]=true;incoming[v]=id;children[u].push_back(id);order.push_back(v);
            }
        }
    }
    std::vector<std::vector<Color>> feasible(allowed.begin(),allowed.end());
    for(auto& row:feasible) {
        if(row.empty()) return std::nullopt;
        std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());
    }

    struct Local {
        std::vector<Color> palette;
        std::vector<std::pair<int,int>> candidate;
        BipartiteMatching matching;
    };
    auto match_children=[&](int u,std::optional<Color> unavailable)->std::optional<Local> {
        Local local;
        const auto& child=children[u];
        auto valid=[&](Color c) {return !unavailable || c!=*unavailable;};
        for(Id id:child) for(Color c:feasible[id]) if(valid(c)) local.palette.push_back(c);
        std::sort(local.palette.begin(),local.palette.end());
        local.palette.erase(std::unique(local.palette.begin(),local.palette.end()),local.palette.end());
        if(local.palette.size()<child.size()) return std::nullopt;
        constexpr Id id_limit=std::numeric_limits<int>::max();
        if(local.palette.size()>=id_limit || child.size()>=id_limit)
            throw std::length_error("forest list coloring matching size");
        for(int i=0;i<static_cast<int>(child.size());++i)
            for(Color c:feasible[child[i]]) if(valid(c)) {
                if(local.candidate.size()==id_limit) throw std::length_error("forest list coloring candidate count");
                int j=static_cast<int>(std::lower_bound(local.palette.begin(),local.palette.end(),c)-local.palette.begin());
                local.candidate.emplace_back(i,j);
            }
        local.matching=bipartite_matching(static_cast<int>(child.size()),
            static_cast<int>(local.palette.size()),local.candidate);
        if(local.matching.edge_ids.size()!=child.size()) return std::nullopt;
        return local;
    };
    for(auto it=order.rbegin();it!=order.rend();++it) {
        const int u=*it;
        if(children[u].empty()) continue;
        const auto local=match_children(u,std::nullopt);
        if(!local) return std::nullopt;
        if(incoming[u]==nil) continue;
        // Color r can be made unused iff it is reachable from an initially unused
        // color along alternating paths, with all child edges still matched.
        std::vector<std::vector<int>> left_by_color(local->palette.size());
        for(auto [i,j]:local->candidate) left_by_color[j].push_back(i);
        std::vector<bool> freeable(local->palette.size());
        std::vector<int> queue;
        for(int j=0;j<static_cast<int>(local->palette.size());++j)
            if(local->matching.right_edge[j]<0) {queue.push_back(j);freeable[j]=true;}
        for(Id j=0;j<queue.size();++j) for(int i:left_by_color[queue[j]]) {
            const int other=local->candidate[local->matching.left_edge[i]].second;
            if(!freeable[other]) {queue.push_back(other);freeable[other]=true;}
        }
        auto& parent_colors=feasible[incoming[u]];
        parent_colors.erase(std::remove_if(parent_colors.begin(),parent_colors.end(),[&](Color c) {
            const auto p=std::lower_bound(local->palette.begin(),local->palette.end(),c);
            return p!=local->palette.end() && *p==c && !freeable[p-local->palette.begin()];
        }),parent_colors.end());
        if(parent_colors.empty()) return std::nullopt;
    }

    std::vector<Color> output(edges.size());
    for(int u:order) if(!children[u].empty()) {
        const auto local=match_children(u,incoming[u]==nil?std::nullopt:std::optional<Color>{output[incoming[u]]});
        if(!local) throw std::logic_error("forest list coloring witness invariant");
        for(int id:local->matching.edge_ids) {
            const auto [i,j]=local->candidate[id];
            output[children[u][i]]=local->palette[j];
        }
    }
    return output;
}

}  // namespace eez::daily
