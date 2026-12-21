#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalBipartiteMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBipartiteMatching.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct IncrementalMatchingInsertion { std::size_t edge_id; bool grew; };
struct IncrementalBipartiteCover { std::vector<int> left,right; };

class IncrementalBipartiteMatching {
    using Id = std::size_t;
    static constexpr Id absent = std::numeric_limits<Id>::max();
    std::vector<std::pair<int,int>> edges;
    std::vector<std::vector<Id>> adjacency;
    std::vector<int> mate_l,mate_r,frontier,roots;
    std::vector<Id> matched,pred,seen_l,seen_r,root_slot;
    Id epoch = 1;
    int cardinality = 0;

    static std::size_t checked(int size) {
        if (size < 0) throw std::invalid_argument("negative bipartite matching side size");
        return size;
    }
    void check_left(int v) const {
        if (v < 0 || static_cast<Id>(v) >= mate_l.size())
            throw std::out_of_range("incremental matching left vertex");
    }
    void check_right(int v) const {
        if (v < 0 || static_cast<Id>(v) >= mate_r.size())
            throw std::out_of_range("incremental matching right vertex");
    }
    bool reachable(int u) const { return mate_l[u] < 0 || seen_l[u] == epoch; }
    void remove_root(int u) {
        const Id slot = root_slot[u];
        roots[slot] = roots.back();
        root_slot[roots[slot]] = slot;
        roots.pop_back(); root_slot[u] = absent;
    }
    int visit_right(Id id,int v) {
        if (seen_r[v] == epoch) return -1;
        seen_r[v] = epoch; pred[v] = id;
        const int u = mate_r[v];
        if (u < 0) return v;
        if (!reachable(u)) { seen_l[u] = epoch; frontier.push_back(u); }
        return -1;
    }
    int explore() {
        for (Id i = 0; i < frontier.size(); ++i) {
            const int u = frontier[i];
            for (Id e : adjacency[u]) if (e != matched[u]) {
                const int v = visit_right(e,edges[e].second);
                if (v >= 0) return v;
            }
        }
        return -1;
    }
    void rebuild() {
        ++epoch;
        frontier = roots; // Skip free left vertices that have no edges.
        if (explore() >= 0) throw std::logic_error("nonmaximum incremental matching");
        frontier.clear();
    }
    void augment(int v) {
        while (v >= 0) {
            const Id e = pred[v];
            const int u = edges[e].first, next = mate_l[u];
            if (next < 0) remove_root(u);
            mate_l[u] = v; mate_r[v] = u; matched[u] = e;
            v = next;
        }
        ++cardinality;
        rebuild();
    }

public:
    IncrementalBipartiteMatching(int left,int right)
        : adjacency(checked(left)),mate_l(left,-1),mate_r(checked(right),-1),
          matched(left,absent),pred(right,absent),seen_l(left),seen_r(right),root_slot(left,absent) {}

    int size() const { return cardinality; }
    int mate_left(int u) const { check_left(u); return mate_l[u]; }
    int mate_right(int v) const { check_right(v); return mate_r[v]; }
    std::optional<Id> matched_edge(int u) const {
        check_left(u);
        return matched[u] == absent ? std::nullopt : std::optional{matched[u]};
    }
    IncrementalMatchingInsertion insert(int u,int v) {
        check_left(u); check_right(v);
        const Id id = edges.size();
        if (adjacency[u].empty() && mate_l[u] < 0) {
            root_slot[u] = roots.size(); roots.push_back(u);
        }
        edges.emplace_back(u,v); adjacency[u].push_back(id);
        if (!reachable(u) || seen_r[v] == epoch) return {id,false};
        int end = visit_right(id,v);
        if (end < 0) end = explore();
        frontier.clear();
        if (end >= 0) { augment(end); return {id,true}; }
        return {id,false};
    }
    IncrementalBipartiteCover minimum_vertex_cover() const {
        IncrementalBipartiteCover answer;
        for (Id u = 0; u < mate_l.size(); ++u)
            if (!reachable(static_cast<int>(u))) answer.left.push_back(static_cast<int>(u));
        for (Id v = 0; v < mate_r.size(); ++v)
            if (seen_r[v] == epoch) answer.right.push_back(static_cast<int>(v));
        return answer;
    }
};

} // namespace eez::daily
