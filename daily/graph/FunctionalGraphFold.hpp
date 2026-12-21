#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FunctionalGraphFold.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraphFold.hpp.html
#include "FunctionalGraph.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Combine>
class FunctionalGraphFold {
    using U = std::uint64_t;
    using Size = std::size_t;
    std::vector<T> label_, aggregate_, seg_;
    Size base_ = 1;
    T id_;
    Combine combine_;

    FunctionalGraph graph_;

    T range(Size l, Size r) const {
        T left = id_, right = id_;
        for (l += base_, r += base_; l < r; l /= 2, r /= 2) {
            if (l % 2) left = combine_(left, seg_[l++]);
            if (r % 2) right = combine_(seg_[--r], right);
        }
        return combine_(left, right);
    }

    T cyclic_fold(int start, int end, int at, int steps) const {
        if (steps <= end - at) return range(at, at + steps);
        return combine_(range(at, end), range(start, start + (steps - (end - at))));
    }

public:
    struct Occurrences { U first, period; };

    FunctionalGraphFold(std::span<const int> successor, std::span<const T> labels,
                        T identity, Combine combine)
        : label_(labels.begin(), successor.size() == labels.size() ? labels.end() :
                 throw std::invalid_argument("functional graph needs one label per vertex")),
          aggregate_(labels.size(), identity),
          id_(std::move(identity)), combine_(std::move(combine)),
          graph_(successor,
                 [&](int v, int p, int a, bool block) {
                     if (block) aggregate_[v] = combine_(combine_(label_[v], aggregate_[p]), aggregate_[a]);
                     else aggregate_[v] = label_[v];
                 }) {
        // No padded cycle is needed for queries; power-of-two padding only backs the segment tree.
        if (graph_.cyclic_.size() > seg_.max_size() / 4)
            throw std::length_error("functional graph cycle table too large");
        while (base_ < graph_.cyclic_.size()) base_ *= 2;
        seg_.assign(2 * base_, id_);
        for (Size i = 0; i < graph_.cyclic_.size(); ++i) seg_[base_ + i] = label_[graph_.cyclic_[i]];
        for (Size i = base_; --i;) seg_[i] = combine_(seg_[2 * i], seg_[2 * i + 1]);
    }

    int jump(int v, U steps) const { return graph_.jump(v, steps); }

    T fold(int v, U steps) const {
        graph_.check(v);
        const U depth = graph_.data_[v].depth;
        T result = id_;
        auto visit = [&](int w, bool block) {
            result = combine_(result, block ? aggregate_[w] : label_[w]);
        };
        if (steps <= depth) {
            graph_.tail(v, static_cast<int>(depth - steps), visit);
            return result;
        }
        graph_.tail(v, 0, visit);
        const auto& d = graph_.data_[v];
        const auto [start, length] = graph_.cycles_[d.cycle];
        U laps = (steps - depth) / length;
        const int rem = static_cast<int>((steps - depth) % length), at = start + d.pos;
        if (laps) {
            T lap = cyclic_fold(start, start + length, at, length);
            while (laps) {
                if (laps & 1) result = combine_(result, lap);
                laps >>= 1;
                if (laps) lap = combine_(lap, lap);
            }
        }
        return rem ? combine_(result, cyclic_fold(start, start + length, at, rem)) : result;
    }

    std::optional<Occurrences> occurrences(int from, int target) const {
        int first = graph_.distance(from, target);
        if (first < 0) return std::nullopt;
        const auto& b = graph_.data_[target];
        return Occurrences{U(first), b.depth ? U(0) : U(graph_.cycles_[b.cycle].second)};
    }
};

} // namespace eez::daily
