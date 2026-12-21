#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/WeightedMatroidIntersection.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/WeightedMatroidIntersection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::matroid {
struct Exchange {
    bool addable = false;
    std::vector<int> remove;
};
struct WeightedSet {
    __int128_t weight;
    std::vector<int> ids;
};

// Each oracle returns n rows for a common independent set I. For x outside I,
// addable indicates I+x independent, else remove lists y in I with I-y+x
// independent. All exchanges are implicit when addable is true.
template<class Oracle1, class Oracle2>
std::vector<WeightedSet> weighted_intersection(
    const std::vector<long long>& weight, Oracle1 oracle1, Oracle2 oracle2,
    int cap = std::numeric_limits<int>::max()) {
    if (cap < 0) throw std::invalid_argument("negative cardinality cap");
    if (weight.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("too many matroid elements");
    using Wide = __int128_t;
    constexpr Wide inf = Wide(1) << 120;
    const int n = static_cast<int>(weight.size());
    std::vector<WeightedSet> history(1, WeightedSet{0, {}});
    if (!cap || !n) return history;
    std::vector<unsigned char> chosen(n), sink(n);
    std::vector<Wide> cost(n), dist(n);
    std::vector<std::int64_t> steps(n);
    std::vector<int> pred(n);
    using Arc = std::pair<int, int>;
    std::vector<Arc> to_in, to_out;
    for (int rank = 0; rank < std::min(cap, n); ++rank) {
        const auto& current = history.back().ids;
        to_in.clear();
        to_out.clear();
        for (int i = 0; i < n; ++i) cost[i] = chosen[i] ? Wide(weight[i]) : -Wide(weight[i]);
        std::fill(dist.begin(), dist.end(), inf);
        std::fill(pred.begin(), pred.end(), -1);
        std::fill(sink.begin(), sink.end(), 0);
        bool source_exists = false, sink_exists = false;
        auto load = [&](const std::vector<Exchange>& table, bool first) {
            if (table.size() != weight.size()) throw std::invalid_argument("wrong exchange table size");
            for (int x = 0; x < n; ++x) if (!chosen[x]) {
                const auto& row = table[x];
                if (row.addable) {
                    if (first) {
                        source_exists = true;
                        dist[x] = cost[x];
                        steps[x] = 0;
                    } else {
                        sink_exists = true;
                        sink[x] = 1;
                    }
                    // A proper prefix before a second source closes a circuit
                    // via the first source, since that exchange is always
                    // allowed. Its cost is nonnegative and dropping it improves
                    // the lexicographic path. Symmetrically skip leaving sinks.
                    continue;
                }
                for (int y : row.remove) {
                    if (y < 0 || y >= n || !chosen[y]) throw std::invalid_argument("invalid exchange removal");
                    if (first) to_out.emplace_back(y, x);
                    else to_in.emplace_back(x, y);
                }
            }
        };
        load(oracle1(current, n), true);
        if (!source_exists) break;
        load(oracle2(current, n), false);
        if (!sink_exists) break;

        // Vertex length counts removed weights positively, added weights
        // negatively. Initialize the length of a single-vertex path.
        auto relax = [&](const std::vector<Arc>& arcs) {
            bool changed = false;
            for (auto [u, v] : arcs) if (dist[u] != inf) {
                const Wide d = dist[u] + cost[v];
                const auto s = steps[u] + 1;
                if (d < dist[v] || (d == dist[v] && s < steps[v])) {
                    dist[v] = d;
                    steps[v] = s;
                    pred[v] = u;
                    changed = true;
                }
            }
            return changed;
        };
        // Every simple path from an excluded vertex uses at most rank selected
        // vertices. A sweep propagates two edges (excluded->selected->excluded).
        for (int pass = 0; pass < rank; ++pass) {
            const bool a = relax(to_in);
            const bool b = relax(to_out);
            if (!a && !b) break;
        }

        int target = -1;
        for (int i = 0; i < n; ++i) if (sink[i] && dist[i] != inf &&
            (target < 0 || dist[i] < dist[target] ||
             (dist[i] == dist[target] && steps[i] < steps[target]))) target = i;
        if (target < 0) break;

        // Schrijver, Combinatorial Optimization, §41.3 Theorems 41.5–41.7:
        // the current set is extreme; a lexicographically shortest path
        // (length, number of arcs) augments to another extreme set.
        for (int v = target; v >= 0; v = pred[v]) {
            const int u = pred[v];
            if (u >= 0 && (steps[u] + 1 != steps[v] || dist[u] + cost[v] != dist[v]))
                throw std::logic_error("inconsistent matroid exchange table");
            chosen[v] ^= 1;
        }
        WeightedSet next{0, {}};
        next.ids.reserve(static_cast<std::size_t>(rank) + 1);
        for (int i = 0; i < n; ++i) if (chosen[i]) {
            next.weight += weight[i];
            next.ids.push_back(i);
        }
        if (next.ids.size() != static_cast<std::size_t>(rank) + 1)
            throw std::logic_error("invalid matroid augmenting path");
        history.push_back(std::move(next));
    }
    return history;
}

template<class Predicate>
auto from_independent(Predicate predicate) {
    return [predicate = std::move(predicate)](const std::vector<int>& chosen, int n) mutable {
        if (n < 0) throw std::invalid_argument("negative ground-set size");
        std::vector<Exchange> result(n);
        std::vector<unsigned char> used(n);
        for (int y : chosen) {
            if (y < 0 || y >= n || used[y]) throw std::invalid_argument("invalid chosen element");
            used[y] = 1;
        }
        auto test = chosen;
        test.push_back(-1);
        for (int x = 0; x < n; ++x) if (!used[x]) {
            test.back() = x;
            auto& row = result[x];
            row.addable = predicate(std::as_const(test));
            if (row.addable) continue;
            test.pop_back();
            for (std::size_t i = 0; i < chosen.size(); ++i) {
                test[i] = x;
                if (predicate(std::as_const(test))) row.remove.push_back(chosen[i]);
                test[i] = chosen[i];
            }
            test.push_back(-1);
        }
        return result;
    };
}
} // namespace eez::fast::matroid
