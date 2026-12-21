#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/WidthOrder.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/WidthOrder.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::width_order {
enum class Status { found, impossible, unknown };
struct Result {
    Status status;
    std::vector<int> order;             // first eliminated to last
    std::vector<std::vector<int>> bags; // indexed by eliminated vertex
    std::vector<int> parent;            // -1 at root
    std::size_t states;                 // expanded search nodes after peeling
};

namespace detail {
using Mask = std::uint64_t;
using Graph = std::array<Mask,64>;

inline Mask bit(int i) { return Mask(1) << i; }

// Test whether a neighborhood becomes a clique by deleting <=1 vertex.
// Any exceptional vertex must be an endpoint of the first missing edge.
template<class Clique>
int exception(int x,int y,Clique clique_without) {
    if (clique_without(x)) return x;
    if (clique_without(y)) return y;
    return -1;
}

struct Search {
    int k;
    std::size_t limit, states = 0;
    std::set<Mask> failed;
    std::vector<int> path;
    Search(int k_,std::size_t limit_) : k(k_), limit(limit_) {}

    static bool complete(const Graph& g,Mask set) {
        for (Mask v = set; v; v &= v-1) {
            int x = std::countr_zero(v);
            if ((set & ~bit(x) & ~g[x]) != 0) return false;
        }
        return true;
    }

    Status solve(const Graph& g,Mask live) {
        if (!live) return Status::found;
        if (failed.contains(live)) return Status::impossible;
        if (states >= limit) return Status::unknown;
        ++states;
        int best = -1, score = 5000;
        Mask choices = 0;
        for (Mask todo = live; todo; todo &= todo-1) {
            int v = std::countr_zero(todo);
            Mask h = g[v];
            if (std::popcount(h) > k) continue;
            // Equivalent by swapping twin vertices in the residual graph.
            bool twin = false;
            for (Mask c = choices; c; c &= c-1) {
                int w = std::countr_zero(c);
                if ((h ^ g[w]) & ~(bit(v)|bit(w))) continue;
                twin = true;
                break;
            }
            if (twin) continue;
            int fill = 0, x = -1, y = -1;
            for (Mask a = h; a; a &= a-1) {
                int u = std::countr_zero(a);
                Mask misses = h & ~bit(u) & ~g[u];
                fill += std::popcount(misses);
                if (x == -1 && misses) {
                    x = u;
                    y = std::countr_zero(misses);
                }
            }
            if (!fill || exception(x,y,[&](int u) { return complete(g,h & ~bit(u)); }) >= 0) {
                choices = bit(v);
                best = v;
                break;
            }
            choices |= bit(v);
            if (fill < score) best = v, score = fill;
        }
        while (choices) {
            int v = best == -1 ? std::countr_zero(choices) : best;
            best = -1;
            choices ^= bit(v);
            auto next = g;
            for (Mask h = g[v]; h; h &= h-1) {
                int w = std::countr_zero(h);
                next[w] = (g[w] | g[v]) & ~bit(w) & ~bit(v);
            }
            path.push_back(v);
            Status result = solve(next,live ^ bit(v));
            if (result != Status::impossible) return result;
            path.pop_back();
        }
        // For a given live set, two vertices are adjacent iff the input
        // has a path between them with only eliminated internal vertices.
        failed.insert(live);
        return Status::impossible;
    }
};
} // namespace detail

// Exact for k<=2. For larger k, "unknown" is not a negative certificate.
inline Result find(int n,const std::vector<std::pair<int,int>>& edges,int k,
                   std::size_t state_limit = 100000) {
    if (n < 0 || k < 0 || k > 63) throw std::invalid_argument("invalid size or width");
    using V = std::vector<int>;
    std::vector<std::set<int>> adj(n);
    for (auto [u,v] : edges) {
        if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range("vertex index");
        if (u == v || !adj[u].insert(v).second) throw std::invalid_argument("not a simple graph");
        adj[v].insert(u);
    }
    Result answer{Status::found,{},std::vector<V>(n),V(n,-1),0};
    answer.order.reserve(n);
    std::vector<unsigned char> removed(n), queued(n,1);
    V work;
    work.reserve(n);
    for (int v = 0; v < n; ++v) work.push_back(v);

    auto eliminate = [&](int v,bool enqueue) {
        answer.order.push_back(v);
        auto& bag = answer.bags[v];
        bag.reserve(1+adj[v].size());
        bag.push_back(v);
        for (int u : adj[v]) {
            adj[u].erase(v);
            for (int w : bag) if (w != v && !adj[u].contains(w)) {
                adj[u].insert(w);
                adj[w].insert(u);
            }
            bag.push_back(u);
            if (enqueue && !queued[u]) {
                queued[u] = 1;
                work.push_back(u);
            }
        }
        adj[v].clear();
        removed[v] = 1;
    };
    auto missing = [&](int v,int omit)->std::pair<int,int> {
        for (int a : adj[v]) if (a != omit)
            for (int b : adj[v]) if (b != omit && a < b && !adj[a].contains(b))
                return {a,b};
        return {-1,-1};
    };
    while (!work.empty()) {
        int v = work.back();
        work.pop_back();
        queued[v] = 0;
        if (int(adj[v].size()) > k) continue;
        if (adj[v].size() > 2) {
            auto [x,y] = missing(v,-1);
            if (x != -1 && detail::exception(x,y,[&](int z) {
                    return missing(v,z).first == -1;
                }) < 0) continue;
        }
        // If all missing edges meet one neighbor x, filling N(v) and
        // deleting v gives exactly the minor contracting v into x.
        eliminate(v,true);
    }

    detail::Search solver(k,state_limit);
    auto fail = [&](Status status) { return Result{status,{},{},{},solver.states}; };
    V index(n,-1);
    for (int start = 0; start < n; ++start) if (!removed[start]) {
        V comp{start};
        index[start] = 0;
        bool candidate = false;
        for (std::size_t i = 0; i < comp.size(); ++i) {
            int v = comp[i];
            candidate |= int(adj[v].size()) <= k;
            for (int u : adj[v]) if (index[u] < 0) {
                index[u] = int(comp.size());
                comp.push_back(u);
            }
        }
        if (!candidate) return fail(Status::impossible);
        if (comp.size() > 64) return fail(Status::unknown);
        detail::Graph g{};
        for (int v : comp) for (int u : adj[v]) g[index[v]] |= detail::bit(index[u]);
        solver.failed.clear();
        solver.path.clear();
        detail::Mask live = comp.size() == 64 ? ~detail::Mask(0) : detail::bit(int(comp.size()))-1;
        auto status = solver.solve(g,live);
        if (status != Status::found) return fail(status);
        for (int i : solver.path) eliminate(comp[i],false);
    }
    answer.states = solver.states;
    for (int i = 0; i < n; ++i) index[answer.order[i]] = i;
    for (int v = 0; v < n; ++v) {
        int p = answer.order.back();
        for (int u : answer.bags[v]) if (u != v && index[u] < index[p]) p = u;
        if (v != p) answer.parent[v] = p;
    }
    return answer;
}
} // namespace eez::fast::width_order
