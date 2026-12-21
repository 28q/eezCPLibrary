#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IndependentSetIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/IndependentSetIndex.hpp.html
#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class IndependentSetIndex {
public:
    using Mask = std::uint64_t;
    using Score = __int128_t;
    struct Result { Score score; Mask vertices; };

private:
    using R = std::uint32_t;
    using Size = std::size_t;
    unsigned left_ = 0;
    Mask full_ = 0, loops_ = 0, positive_ = 0;
    std::vector<std::int64_t> weights_;
    std::vector<Mask> neighbors_;
    std::vector<Score> right_score_;
    std::vector<R> right_mask_;

    static bool better(Result a, Result b) {
        return a.score > b.score || (a.score == b.score && a.vertices < b.vertices);
    }

public:
    IndependentSetIndex(std::span<const std::int64_t> weights,
                        std::span<const std::pair<int, int>> edges,
                        Size max_table_entries = Size(1) << 23) {
        if (weights.size() > 46) throw std::length_error("independent set supports at most 46 vertices");
        const auto n = static_cast<unsigned>(weights.size());
        left_ = (n + 1) / 2;
        const Size states = Size(1) << (n - left_);
        if (states > max_table_entries) throw std::length_error("independent set right table budget exceeded");
        full_ = (Mask(1) << n) - 1;
        weights_.assign(weights.begin(), weights.end());
        neighbors_.resize(n);
        for (unsigned i = 0; i < n; ++i) if (weights_[i] > 0) positive_ |= Mask(1) << i;
        for (const auto& [u, v] : edges) {
            if (u < 0 || v < 0 || static_cast<unsigned>(u) >= n || static_cast<unsigned>(v) >= n)
                throw std::out_of_range("independent set edge endpoint outside graph");
            if (u == v) loops_ |= Mask(1) << u;
            else {
                neighbors_[u] |= Mask(1) << v;
                neighbors_[v] |= Mask(1) << u;
            }
        }
        right_score_.resize(states);
        right_mask_.resize(states);
        for (Size s = 1; s < states; ++s) {
            const auto i = std::countr_zero(s);
            const unsigned v = left_ + i;
            const Size rest = s & (s - 1);
            Result best{right_score_[rest], right_mask_[rest]};
            if (((positive_ & ~loops_) >> v) & 1) {
                const Size next = rest & ~(neighbors_[v] >> left_);
                const Result include{right_score_[next] + weights_[v], right_mask_[next] | (R(1) << i)};
                if (better(include, best)) best = include;
            }
            right_score_[s] = best.score;
            right_mask_[s] = static_cast<R>(best.vertices);
        }
    }

    Mask full_mask() const { return full_; }

    std::optional<Result> best(Mask allowed, Mask required = 0) const {
        if ((allowed | required) & ~full_)
            throw std::out_of_range("independent set query mask outside graph");
        if ((required & ~allowed) || (required & loops_)) return std::nullopt;
        Score fixed = 0;
        Mask free = allowed & positive_ & ~loops_ & ~required;
        for (Mask r = required; r; r &= r - 1) {
            const auto i = std::countr_zero(r);
            if (neighbors_[i] & required) return std::nullopt;
            fixed += weights_[i];
            free &= ~neighbors_[i];
        }
        Result answer{fixed, required};
        const Mask left = free & ((Mask(1) << left_) - 1);
        const auto visit = [&](const auto& self, Mask todo, Mask right, Result current) -> void {
            if (!todo) {
                current.score += right_score_[right];
                current.vertices |= Mask(right_mask_[right]) << left_;
                if (better(current, answer)) answer = current;
                return;
            }
            const auto i = std::countr_zero(todo);
            todo &= todo - 1;
            self(self, todo, right, current);
            self(self, todo & ~neighbors_[i], right & ~(neighbors_[i] >> left_),
                 Result{current.score + weights_[i], current.vertices | (Mask(1) << i)});
        };
        visit(visit, left, free >> left_, answer);
        return answer;
    }
};

} // namespace eez::daily
