#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/incremental_scc_events.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/incremental_scc_events.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct IncrementalSccEvent {
    int prefix, u, v;
};

namespace incremental_scc_detail {
struct Arc { int u, v, time; };

class Solver {
    std::vector<int> index_;
    std::vector<IncrementalSccEvent> events_;

    std::pair<std::vector<Arc>, std::vector<Arc>>
    split(std::vector<Arc>& arcs, int mid, bool leaf) {
        std::vector<int> label;
        auto compact = [&](int u) {
            if (index_[u] < 0) {
                index_[u] = static_cast<int>(label.size());
                label.push_back(u);
            }
            return index_[u];
        };
        for (auto& e : arcs) {
            e.u = compact(e.u);
            e.v = compact(e.v);
        }
        const int n = static_cast<int>(label.size()), m = static_cast<int>(arcs.size());
        std::vector<int> out(n, -1), in(n, -1), next_out(m), next_in(m);
        for (int i = 0; i < m; ++i) if (arcs[i].time <= mid) {
            const auto [u, v, time] = arcs[i];
            next_out[i] = std::exchange(out[u], i);
            next_in[i] = std::exchange(in[v], i);
        }
        for (int u : label) index_[u] = -1;

        // Iterative Kosaraju, consuming forward adjacency cursors.
        std::vector<unsigned char> seen(n);
        std::vector<int> stack, order;
        order.reserve(n);
        for (int i = 0; i < n; ++i) if (!seen[i]) {
            seen[i] = 1;
            stack.push_back(i);
            while (!stack.empty()) {
                const int v = stack.back(), j = out[v];
                if (j < 0) {
                    order.push_back(v);
                    stack.pop_back();
                } else {
                    out[v] = next_out[j];
                    const int u = arcs[j].v;
                    if (!seen[u]) {
                        seen[u] = 1;
                        stack.push_back(u);
                    }
                }
            }
        }
        std::vector<int> comp(n, -1), rep;
        for (auto it = order.rbegin(); it != order.rend(); ++it) if (comp[*it] < 0) {
            const int c = static_cast<int>(rep.size());
            int smallest = label[*it];
            comp[*it] = c;
            stack.push_back(*it);
            while (!stack.empty()) {
                const int v = stack.back();
                stack.pop_back();
                smallest = std::min(smallest, label[v]);
                for (int j = in[v]; j >= 0; j = next_in[j]) {
                    const int u = arcs[j].u;
                    if (comp[u] < 0) {
                        comp[u] = c;
                        stack.push_back(u);
                    }
                }
            }
            rep.push_back(smallest);
        }

        if (leaf) {
            for (int v = 0; v < n; ++v)
                if (label[v] != rep[comp[v]]) events_.push_back({mid, rep[comp[v]], label[v]});
            return {};
        }
        std::pair<std::vector<Arc>, std::vector<Arc>> parts;
        auto& [left, right] = parts;
        for (auto [u, v, time] : arcs) {
            if (comp[u] != comp[v]) right.push_back({rep[comp[u]], rep[comp[v]], time});
            else if (time <= mid) left.push_back({label[u], label[v], time});
            // Later arcs internal to an already contracted SCC are irrelevant.
        }
        return parts;
    }

    void divide(std::vector<Arc> arcs, int lo, int hi) {
        if (arcs.empty()) return;
        const int mid = lo + (hi - lo) / 2;
        auto [left, right] = split(arcs, mid, lo == hi);
        if (lo == hi) return;
        // Release the parent partition before recursion; siblings are disjoint.
        std::vector<Arc>().swap(arcs);
        divide(std::move(left), lo, mid);
        divide(std::move(right), mid + 1, hi);
    }

public:
    explicit Solver(int n) : index_(n, -1) {}

    std::vector<IncrementalSccEvent> run(const std::vector<std::pair<int, int>>& edges) {
        const int n = static_cast<int>(index_.size()), m = static_cast<int>(edges.size());
        std::vector<Arc> arcs;
        arcs.reserve(edges.size());
        for (int i = 0; i < m; ++i) {
            const auto [u, v] = edges[i];
            if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range("edge endpoint");
            if (u != v) arcs.push_back({u, v, i + 1});
        }
        if (m) divide(std::move(arcs), 1, m);
        return std::move(events_);
    }
};
} // namespace incremental_scc_detail

// Replay with a DSU. After consuming ALL events with prefix <= p, the
// partition is the SCC partition after inserting edges[0:p].
// Each event joins different DSU components; intermediate equal-time
// partitions have no graph meaning.
inline std::vector<IncrementalSccEvent> incremental_scc_events(
    int vertices, const std::vector<std::pair<int, int>>& edges) {
    if (vertices < 0) throw std::invalid_argument("negative vertex count");
    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("too many edge insertions");
    return incremental_scc_detail::Solver(vertices).run(edges);
}
} // namespace eez::daily
