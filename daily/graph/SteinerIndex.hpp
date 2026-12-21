#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SteinerIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/SteinerIndex.hpp.html
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class SteinerIndex {
public:
    using Mask = std::size_t;
    using Cost = __uint128_t;
    struct Arc { int from, to; std::uint64_t weight; };
    struct Tree { Cost cost; std::vector<std::size_t> edges; };

private:
    using Size = std::size_t;
    static constexpr Cost inf = ~Cost(0);
    int n_;
    Mask masks_ = 1;
    std::vector<Arc> arcs_;
    std::vector<Cost> distance_;
    std::vector<Size> choice_; // 0=terminal seed; 1..m=arc+1; greater=split+m+1.

    Size slot(Mask mask, int v) const { return mask * static_cast<Size>(n_) + v; }
    void vertex(int v) const {
        if (v < 0 || v >= n_) throw std::out_of_range("Steiner vertex outside graph");
    }
    void query(int root, Mask mask) const {
        vertex(root);
        if (mask >= masks_) throw std::out_of_range("Steiner terminal mask outside index");
    }

public:
    SteinerIndex(int n, std::span<const Arc> arcs, std::span<const int> terminals,
                 Size max_states = 4'000'000) : n_(n) {
        if (n < 0) throw std::invalid_argument("negative Steiner graph size");
        if (terminals.size() >= std::numeric_limits<Mask>::digits)
            throw std::length_error("too many Steiner terminals");
        masks_ = Mask(1) << terminals.size();
        if ((n && masks_ > max_states / static_cast<Size>(n)) ||
            arcs.size() > std::numeric_limits<Size>::max() - masks_)
            throw std::length_error("Steiner state budget exceeded");
        const Size states = masks_ * static_cast<Size>(n);
        if (states > distance_.max_size() || states > choice_.max_size())
            throw std::length_error("Steiner table too large");
        std::vector<bool> is_terminal(n);
        for (int v : terminals) {
            vertex(v);
            if (is_terminal[v]) throw std::invalid_argument("Steiner terminals must be distinct");
            is_terminal[v] = true;
        }
        std::vector<std::vector<Size>> incoming(n);
        for (Size i = 0; i < arcs.size(); ++i) {
            vertex(arcs[i].from); vertex(arcs[i].to);
            incoming[arcs[i].to].push_back(i);
        }
        arcs_.assign(arcs.begin(), arcs.end());
        distance_.assign(states, inf);
        choice_.resize(states);
        for (Size i = 0; i < terminals.size(); ++i) distance_[slot(Mask(1) << i, terminals[i])] = 0;

        using Entry = std::pair<Cost, int>;
        for (Mask mask = 1; mask < masks_; ++mask) {
            const Mask low = mask & -mask;
            const Size offset = slot(mask, 0);
            for (Mask part = (mask - 1) & mask; part; part = (part - 1) & mask) {
                if (!(part & low)) continue;
                const Size a = slot(part, 0), b = slot(mask ^ part, 0);
                for (int v = 0; v < n; ++v) {
                    const Cost x = distance_[a + v], y = distance_[b + v];
                    if (x == inf || y == inf || x + y >= distance_[offset + v]) continue;
                    distance_[offset + v] = x + y;
                    choice_[offset + v] = arcs_.size() + 1 + part;
                }
            }
            std::vector<Entry> seeds;
            for (int v = 0; v < n; ++v)
                if (distance_[offset + v] != inf) seeds.emplace_back(distance_[offset + v], v);
            std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pq(std::greater<Entry>(), std::move(seeds));
            while (!pq.empty()) {
                const auto [cost, v] = pq.top();
                pq.pop();
                if (cost != distance_[offset + v]) continue;
                for (Size i : incoming[v]) {
                    const auto& e = arcs_[i];
                    const Cost next = cost + e.weight;
                    if (next >= distance_[offset + e.from]) continue;
                    distance_[offset + e.from] = next;
                    choice_[offset + e.from] = i + 1;
                    pq.emplace(next, e.from);
                }
            }
        }
    }

    Mask full_mask() const { return masks_ - 1; }

    std::optional<Cost> cost(int root, Mask mask) const {
        query(root, mask);
        if (!mask) return Cost(0);
        const Cost d = distance_[slot(mask, root)];
        return d == inf ? std::nullopt : std::optional<Cost>(d);
    }

    std::optional<Tree> tree(int root, Mask mask) const {
        const auto d = cost(root, mask);
        if (!d) return std::nullopt;
        Tree result{*d, {}};
        if (!mask) return result;
        std::vector<bool> seen_state(distance_.size()), used_arc(arcs_.size()), seen_vertex(n_);
        std::vector<std::vector<Size>> outgoing(n_);
        std::vector<std::pair<Mask, int>> pending{{mask, root}};
        while (!pending.empty()) {
            const auto [s, v] = pending.back();
            pending.pop_back();
            const Size i = slot(s, v);
            if (seen_state[i]) continue;
            seen_state[i] = true;
            const Size step = choice_[i];
            if (!step) continue;
            if (step > arcs_.size()) {
                const Mask a = step - arcs_.size() - 1;
                pending.emplace_back(s ^ a, v);
                pending.emplace_back(a, v);
            } else {
                const Size a = step - 1;
                if (!used_arc[a]) {
                    used_arc[a] = true;
                    outgoing[v].push_back(a);
                }
                pending.emplace_back(s, arcs_[a].to);
            }
        }
        // Discover an arborescence inside the union of the saved derivations.
        std::vector<int> order{root};
        seen_vertex[root] = true;
        for (Size i = 0; i < order.size(); ++i)
            for (Size a : outgoing[order[i]]) {
                const int v = arcs_[a].to;
                if (seen_vertex[v]) continue;
                seen_vertex[v] = true;
                order.push_back(v);
                result.edges.push_back(a);
            }
        return result;
    }
};

} // namespace eez::daily
