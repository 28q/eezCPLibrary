#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BottleneckShortestRoutes.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BottleneckShortestRoutes.hpp.html

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class BottleneckShortestRoutes {
public:
    using Value = std::uint64_t;
    struct Arc { int from, to; Value risk, length; };
    struct Route {
        Value risk;
        // nullopt means reachable, but the optimal length exceeds Value.
        std::optional<Value> length;
        std::vector<std::size_t> edges;
    };

    BottleneckShortestRoutes(int n, std::span<const Arc> arcs, int source) : source_(source) {
        if (n <= 0 || source < 0 || source >= n)
            throw std::invalid_argument("BottleneckShortestRoutes: invalid source");
        arcs_.assign(arcs.begin(), arcs.end());
        out_.resize(n);
        for (std::size_t i = 0; i < arcs_.size(); ++i) {
            check(arcs_[i].from);
            check(arcs_[i].to);
            out_[arcs_[i].from].push_back(i);
        }
        bottleneck_ = dijkstra([](Value current, const Arc& e) -> std::optional<Value> {
            return std::max(current, e.risk);
        });
    }

    std::optional<Value> minimum_risk(int target) const {
        check(target);
        return bottleneck_.distance[target];
    }

    std::optional<std::vector<std::size_t>> minimum_risk_path(int target) const {
        if (!minimum_risk(target)) return std::nullopt;
        return recover(bottleneck_, target);
    }

    std::optional<Route> shortest_at_minimum_risk(int target) const {
        const auto risk = minimum_risk(target);
        if (!risk) return std::nullopt;
        return shortest(materialize(*risk), target, *risk);
    }

    // One length-Dijkstra per distinct minimum risk of a reachable target.
    std::vector<std::optional<Route>> shortest_batch(std::span<const int> targets) const {
        std::map<Value, std::vector<std::size_t>> buckets;
        std::vector<std::optional<Route>> result(targets.size());
        for (std::size_t i = 0; i < targets.size(); ++i)
            if (const auto risk = minimum_risk(targets[i])) buckets[*risk].push_back(i);
        for (const auto& [risk, ids] : buckets) {
            const auto search = materialize(risk);
            for (auto i : ids) result[i] = shortest(search, targets[i], risk);
        }
        return result;
    }

private:
    struct Search {
        std::vector<std::optional<Value>> distance;
        std::vector<std::size_t> parent_edge;
    };
    int source_;
    std::vector<Arc> arcs_;
    std::vector<std::vector<std::size_t>> out_;
    Search bottleneck_;

    void check(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= out_.size())
            throw std::invalid_argument("BottleneckShortestRoutes: vertex out of range");
    }

    template<class Extend>
    Search dijkstra(Extend extend) const {
        Search s{std::vector<std::optional<Value>>(out_.size()), std::vector<std::size_t>(out_.size())};
        using Key = std::pair<Value, int>;
        std::priority_queue<Key, std::vector<Key>, std::greater<Key>> heap;
        s.distance[source_] = 0;
        heap.emplace(0, source_);
        while (!heap.empty()) {
            const auto [d, u] = heap.top();
            heap.pop();
            if (s.distance[u] != d) continue;
            for (auto id : out_[u]) {
                const auto& e = arcs_[id];
                const auto nd = extend(d, e);
                if (!nd || (s.distance[e.to] && *s.distance[e.to] <= *nd)) continue;
                s.distance[e.to] = nd;
                s.parent_edge[e.to] = id;
                heap.emplace(*nd, e.to);
            }
        }
        return s;
    }

    Search materialize(Value cap) const {
        return dijkstra([cap](Value current, const Arc& e) -> std::optional<Value> {
            if (e.risk > cap || e.length > std::numeric_limits<Value>::max() - current)
                return std::nullopt;
            return current + e.length;
        });
    }

    std::vector<std::size_t> recover(const Search& s, int target) const {
        std::vector<std::size_t> path;
        for (int v = target; v != source_;) {
            auto id = s.parent_edge[v];
            path.push_back(id);
            v = arcs_[id].from;
        }
        std::reverse(path.begin(), path.end());
        return path;
    }

    Route shortest(const Search& s, int target, Value risk) const {
        if (!s.distance[target]) return {risk, std::nullopt, {}};
        return {risk, s.distance[target], recover(s, target)};
    }
};

} // namespace eez::daily
