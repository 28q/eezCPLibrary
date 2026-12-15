#pragma once
// eez CP Library: https://github.com/28q/eezCPLibrary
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
    struct Vertex { int depth = 0, jump = 0, cycle = -1, pos = 0; };
    std::vector<int> next_, cyclic_;
    std::vector<Vertex> data_;
    std::vector<std::pair<int, int>> cycles_; // (offset, length) in successor order.
    std::vector<T> label_, aggregate_, seg_;
    Size base_ = 1;
    T id_;
    Combine combine_;

    void check(int v) const {
        if (v < 0 || static_cast<Size>(v) >= next_.size())
            throw std::out_of_range("functional graph vertex outside graph");
    }

    int tail(int v, int target, T* result) const {
        while (data_[v].depth > target) {
            const int up = data_[v].jump;
            if (data_[up].depth >= target) {
                if (result) *result = combine_(*result, aggregate_[v]);
                v = up;
            } else {
                if (result) *result = combine_(*result, label_[v]);
                v = next_[v];
            }
        }
        return v;
    }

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
        : id_(std::move(identity)), combine_(std::move(combine)) {
        if (successor.size() != labels.size())
            throw std::invalid_argument("functional graph needs one label per vertex");
        if (successor.size() > static_cast<Size>(std::numeric_limits<int>::max()))
            throw std::length_error("too many functional graph vertices");
        const int n = static_cast<int>(successor.size());
        next_.assign(successor.begin(), successor.end());
        data_.resize(n);
        label_.assign(labels.begin(), labels.end());
        aggregate_.assign(n, id_);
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
            if (data_[p].depth - data_[a].depth == data_[a].depth - data_[b].depth) {
                data_[v].jump = b;
                aggregate_[v] = combine_(combine_(label_[v], aggregate_[p]), aggregate_[a]);
            } else aggregate_[v] = label_[v];
        }
        // No padded cycle is needed for queries; power-of-two padding only backs the segment tree.
        if (cyclic_.size() > seg_.max_size() / 4)
            throw std::length_error("functional graph cycle table too large");
        while (base_ < cyclic_.size()) base_ *= 2;
        seg_.assign(2 * base_, id_);
        for (Size i = 0; i < cyclic_.size(); ++i) seg_[base_ + i] = label_[cyclic_[i]];
        for (Size i = base_; --i;) seg_[i] = combine_(seg_[2 * i], seg_[2 * i + 1]);
    }

    int jump(int v, U steps) const {
        check(v);
        const U depth = data_[v].depth;
        if (steps < depth) return tail(v, static_cast<int>(depth - steps), nullptr);
        const auto& d = data_[v];
        const auto [start, length] = cycles_[d.cycle];
        return cyclic_[start + (U(d.pos) + (steps - depth) % length) % length];
    }

    T fold(int v, U steps) const {
        check(v);
        const U depth = data_[v].depth;
        T result = id_;
        if (steps <= depth) {
            tail(v, static_cast<int>(depth - steps), &result);
            return result;
        }
        tail(v, 0, &result);
        const auto& d = data_[v];
        const auto [start, length] = cycles_[d.cycle];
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
        check(from); check(target);
        const auto& a = data_[from];
        const auto& b = data_[target];
        if (a.cycle != b.cycle) return std::nullopt;
        if (b.depth) {
            if (a.depth < b.depth || tail(from, b.depth, nullptr) != target) return std::nullopt;
            return Occurrences{U(a.depth - b.depth), 0};
        }
        const U len = cycles_[a.cycle].second;
        return Occurrences{U(a.depth) + (U(b.pos) + len - a.pos) % len, len};
    }
};

} // namespace eez::daily
