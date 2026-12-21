#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedSimpleCycles.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DirectedSimpleCycles.hpp.html
#include "StronglyConnectedComponents.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <set>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Johnson's cycle listing; emit receives a non-closed vertex sequence.
// Returning false from emit stops immediately and the function returns false.
template<class Emit>
bool enumerate_directed_simple_cycles(std::vector<std::vector<int>> graph,Emit emit) {
    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("too many directed cycle vertices");
    const int n=static_cast<int>(graph.size());
    for (auto& adj:graph) {
        for (int v:adj) if (v<0 || v>=n) throw std::out_of_range("directed cycle vertex");
        std::sort(adj.begin(),adj.end());
        adj.erase(std::unique(adj.begin(),adj.end()),adj.end());
    }
    for (int low=0;low<n;) {
        std::vector<std::vector<int>> rest(n);
        for (int u=low;u<n;++u)
            rest[u].assign(std::lower_bound(graph[u].begin(),graph[u].end(),low),graph[u].end());
        const auto scc=scc_ids(rest);
        std::vector<int> count(scc.count);
        for (int u=low;u<n;++u) ++count[scc.id[u]];
        int s=low;
        while (s<n && count[scc.id[s]]==1 && !std::binary_search(rest[s].begin(),rest[s].end(),s)) ++s;
        if (s==n) break;
        const int component=scc.id[s];
        std::vector<bool> blocked(n);
        std::vector<std::set<int>> waits(n);
        std::vector<int> path,pending;
        auto unblock=[&](int v) {
            pending.push_back(v);
            while (!pending.empty()) {
                const int u=pending.back(); pending.pop_back();
                if (!blocked[u]) continue;
                blocked[u]=false;
                for (int w:waits[u]) if (blocked[w]) pending.push_back(w);
                waits[u].clear();
            }
        };
        struct Frame { int v; std::size_t next=0; bool found=false; };
        std::vector<Frame> stack;
        auto add=[&](int v){ blocked[v]=true; path.push_back(v); stack.push_back({v,0,false}); };
        add(s);
        while (!stack.empty()) {
            auto& frame=stack.back();
            const int v=frame.v;
            if (frame.next<rest[v].size()) {
                const int w=rest[v][frame.next++];
                if (scc.id[w]!=component) continue;
                if (w==s) {
                    if (!emit(std::span<const int>(path))) return false;
                    frame.found=true;
                } else if (!blocked[w]) add(w);
                continue;
            }
            const bool found=frame.found;
            if (found) unblock(v);
            else for (int w:rest[v]) if (scc.id[w]==component) waits[w].insert(v);
            stack.pop_back(); path.pop_back();
            if (!stack.empty() && found) stack.back().found=true;
        }
        low=s+1;
    }
    return true;
}
}  // namespace eez::daily
