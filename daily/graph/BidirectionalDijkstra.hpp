#pragma once

#include <algorithm>
#include <array>
#include <compare>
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

class BidirectionalDijkstra {
public:
    using Length = std::uint64_t;
    struct Arc { int from, to; Length length; };
    struct Route {
        // nullopt means reachable but the shortest length exceeds Length;
        // in this case the witness is a walk, not necessarily a shortest one.
        std::optional<Length> length;
        std::vector<std::size_t> edges;
    };

    BidirectionalDijkstra(int n, std::span<const Arc> arcs) {
        if (n < 0) throw std::invalid_argument("bidirectional Dijkstra: negative graph size");
        for (int d = 0; d < 2; ++d) {
            adj_[d].resize(n);
            labels_[d].resize(n);
        }
        arcs_.assign(arcs.begin(),arcs.end());
        for (std::size_t i = 0; i < arcs_.size(); ++i) {
            const auto [u,v,w] = arcs_[i];
            check(u);
            check(v);
            adj_[0][u].push_back(i);
            adj_[1][v].push_back(i);
        }
    }

    std::optional<Route> shortest(int source, int target) {
        check(source);
        check(target);
        if (source == target) return Route{0, {}};
        if (++epoch_ == 0) {
            for (auto& side : labels_) for (auto& x : side) x.epoch = 0;
            ++epoch_;
        }
        using Key = std::pair<Distance,int>;
        std::array<std::priority_queue<Key,std::vector<Key>,std::greater<Key>>,2> queues;
        int meeting = -1;
        Distance best{};
        const auto improve = [&](int d, int v, Distance distance, std::size_t id) {
            auto& cur = labels_[d][v];
            if (cur.epoch == epoch_ && cur.distance <= distance) return;
            cur = {epoch_, distance, id};
            queues[d].emplace(distance,v);
            const auto& opposite = labels_[1-d][v];
            if (opposite.epoch == epoch_) {
                const auto total = add(distance,opposite.distance);
                if (meeting < 0 || total < best) {
                    meeting = v;
                    best = total;
                }
            }
        };
        improve(0,source,{},0);
        improve(1,target,{},0);
        int turn = 0;
        while (true) {
            for (int d = 0; d < 2; ++d) {
                auto& q = queues[d];
                while (!q.empty() && labels_[d][q.top().second].distance != q.top().first) q.pop();
            }
            if (queues[0].empty() || queues[1].empty()) break;
            // Frontier distance sum is a lower bound on an undiscovered improvement.
            if (meeting >= 0 && add(queues[0].top().first,queues[1].top().first) >= best) break;
            int d = turn;
            if (queues[1-d].top().first < queues[d].top().first) d = 1-d;
            turn = 1-d;
            const auto [distance, v] = queues[d].top();
            queues[d].pop();
            for (auto id : adj_[d][v]) {
                const auto& e = arcs_[id];
                improve(d,d == 0 ? e.to : e.from,add(distance,{false,e.length}),id);
            }
        }
        if (meeting < 0) return std::nullopt;
        Route result;
        if (!best.overflow) result.length = best.value;
        for (int v = meeting; v != source;) {
            const auto id = labels_[0][v].edge;
            result.edges.push_back(id);
            v = arcs_[id].from;
        }
        std::reverse(result.edges.begin(),result.edges.end());
        for (int v = meeting; v != target;) {
            const auto id = labels_[1][v].edge;
            result.edges.push_back(id);
            v = arcs_[id].to;
        }
        return result;
    }

private:
    struct Distance {
        bool overflow = false;
        Length value = 0;
        auto operator<=>(const Distance&) const = default;
    };
    struct Label { std::uint64_t epoch = 0; Distance distance; std::size_t edge = 0; };
    static Distance add(Distance a, Distance b) {
        if (a.overflow || b.overflow || a.value > std::numeric_limits<Length>::max()-b.value)
            return {true,0};
        return {false,a.value+b.value};
    }
    void check(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= adj_[0].size())
            throw std::invalid_argument("bidirectional Dijkstra: vertex out of range");
    }
    std::uint64_t epoch_ = 0;
    std::vector<Arc> arcs_;
    std::array<std::vector<std::vector<std::size_t>>,2> adj_;
    std::array<std::vector<Label>,2> labels_;
};

} // namespace eez::daily
