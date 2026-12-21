#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FunctionalGraph.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraph.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class FunctionalGraph {
    template<class, class> friend class FunctionalGraphFold;
    using U = std::uint64_t;
    using Size = std::size_t;
    struct Vertex { int depth = 0, jump = 0, cycle = -1, pos = 0; };
    std::vector<int> next_, cyclic_;
    std::vector<Vertex> data_;
    std::vector<std::pair<int, int>> cycles_; // (offset, length) in successor order.
    void check(int v) const {
        if (v < 0 || static_cast<Size>(v) >= next_.size())
            throw std::out_of_range("functional graph vertex outside graph");
    }

    template<class Visit>
    int tail(int v, int target, Visit visit) const {
        while (data_[v].depth > target) {
            const int up = data_[v].jump;
            bool block = data_[up].depth >= target;
            visit(v, block);
            v = block ? up : next_[v];
        }
        return v;
    }
    template<class BuildBlock>
    FunctionalGraph(std::span<const int> successor, BuildBlock build) {
        if (successor.size() > static_cast<Size>(std::numeric_limits<int>::max()))
            throw std::length_error("too many functional graph vertices");
        const int n = static_cast<int>(successor.size());
        next_.assign(successor.begin(), successor.end());
        data_.resize(n);
        std::vector<int> indegree(n), peeled;
        peeled.reserve(n);
        for (int w : successor) { check(w); ++indegree[w]; }
        for (int v = 0; v < n; ++v) if (!indegree[v]) peeled.push_back(v);
        for (Size i = 0; i < peeled.size(); ++i) {
            const int w = next_[peeled[i]];
            if (--indegree[w] == 0) peeled.push_back(w);
        }
        for (int v = 0; v < n; ++v) {
            if (!indegree[v] || data_[v].cycle != -1) continue;
            const int c = static_cast<int>(cycles_.size()), off = static_cast<int>(cyclic_.size());
            int w = v;
            do {
                data_[w] = {0, w, c, static_cast<int>(cyclic_.size()) - off};
                cyclic_.push_back(w);
                w = next_[w];
            } while (w != v);
            cycles_.emplace_back(off, static_cast<int>(cyclic_.size()) - off);
        }
        for (auto it = peeled.rbegin(); it != peeled.rend(); ++it) {
            const int v = *it, p = next_[v], a = data_[p].jump, b = data_[a].jump;
            data_[v] = {data_[p].depth + 1, p, data_[p].cycle, data_[p].pos};
            // Merge equal adjacent tail blocks (lengths 1, 3, 7, ...).
            if (data_[p].depth - data_[a].depth == data_[a].depth - data_[b].depth) {
                data_[v].jump = b;
                build(v, p, a, true);
            } else build(v, p, a, false);
        }
    }
public:
    explicit FunctionalGraph(std::span<const int> successor)
        : FunctionalGraph(successor, [](int,int,int,bool){}) {}
    int size() const { return static_cast<int>(next_.size()); }
    int cycle_count() const { return static_cast<int>(cycles_.size()); }
    int cycle_id(int v) const { check(v); return data_[v].cycle; }
    int depth(int v) const { check(v); return data_[v].depth; }
    int entry(int v) const {
        check(v); const auto& d = data_[v];
        return cyclic_[cycles_[d.cycle].first + d.pos];
    }
    std::span<const int> cycle(int id) const {
        const auto [off,len] = cycles_.at(id);
        return std::span<const int>(cyclic_).subspan(off,len);
    }
    int jump(int v, U steps) const {
        check(v);
        const U depth = data_[v].depth;
        if (steps < depth) return tail(v, static_cast<int>(depth - steps), [](int,bool){});
        const auto& d = data_[v];
        const auto [start, length] = cycles_[d.cycle];
        return cyclic_[start + (U(d.pos) + (steps - depth) % length) % length];
    }

    // First time at target; -1 if unreachable.
    int distance(int from, int target) const {
        check(from); check(target);
        const auto& a = data_[from]; const auto& b = data_[target];
        if (a.cycle != b.cycle) return -1;
        if (b.depth) {
            if (a.depth < b.depth || tail(from, b.depth, [](int,bool){}) != target) return -1;
            return a.depth - b.depth;
        }
        const U len = cycles_[a.cycle].second;
        return static_cast<int>(U(a.depth) + (U(b.pos) + len - a.pos) % len);
    }
};
} // namespace eez::daily
