#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicRangeXorBasis.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangeXorBasis.hpp.html
#include <array>
#include <bit>
#include <concepts>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::unsigned_integral UInt>
requires (!std::same_as<UInt, bool>)
class DynamicRangeXorBasis {
    static constexpr int W = std::numeric_limits<UInt>::digits;
public:
    class Basis {
        friend class DynamicRangeXorBasis;
        std::array<UInt, W> pivot_{};
        std::size_t length_ = 0;
        int rank_ = 0;

        void insert(UInt x) {
            while (x) {
                const int b = std::bit_width(x) - 1;
                if (!pivot_[b]) {
                    pivot_[b] = x;
                    ++rank_;
                    return;
                }
                x ^= pivot_[b];
            }
        }

        void join(const Basis& rhs) {
            if (rank_ == W) return;
            if (rhs.rank_ == W) {
                pivot_ = rhs.pivot_;
                rank_ = W;
                return;
            }
            for (const UInt x : rhs.pivot_) insert(x);
        }

    public:
        int rank() const { return rank_; }

        bool contains(UInt x) const {
            while (x) {
                const int b = std::bit_width(x) - 1;
                if (!pivot_[b]) return false;
                x ^= pivot_[b];
            }
            return true;
        }

        // Every reachable target is attained by exactly 2^exponent index subsets.
        std::optional<std::size_t> multiplicity_exponent(UInt target, UInt seed = 0) const {
            if (!contains(static_cast<UInt>(target ^ seed))) return std::nullopt;
            return length_ - rank_;
        }

        UInt minimum(UInt seed = 0) const {
            for (int b = W - 1; b >= 0; --b)
                if (static_cast<UInt>(seed ^ pivot_[b]) < seed) seed ^= pivot_[b];
            return seed;
        }

        UInt maximum(UInt seed = 0) const {
            for (int b = W - 1; b >= 0; --b)
                if (static_cast<UInt>(seed ^ pivot_[b]) > seed) seed ^= pivot_[b];
            return seed;
        }

        // k indexes distinct unsigned values of seed XOR subset XOR.
        std::optional<UInt> kth(UInt k, UInt seed = 0) const {
            if (rank_ < W && (k >> rank_)) return std::nullopt;
            int remaining = rank_;
            for (int b = W - 1; b >= 0; --b) if (pivot_[b]) {
                const bool want = (k >> --remaining) & UInt{1};
                if (want != static_cast<bool>((seed >> b) & UInt{1})) seed ^= pivot_[b];
            }
            return seed;
        }

        UInt count_less(UInt bound, UInt seed = 0) const {
            UInt answer = 0;
            // While higher bits match, a free pivot splits completions equally.
            // At a fixed bit, the number of remaining pivots is at most W - 1.
            int remaining = rank_;
            for (int b = W - 1; b >= 0; --b) {
                const bool wanted = (bound >> b) & UInt{1};
                const bool current = (seed >> b) & UInt{1};
                if (pivot_[b]) {
                    --remaining;
                    if (wanted) answer += static_cast<UInt>(UInt{1} << remaining);
                    if (wanted != current) seed ^= pivot_[b];
                } else if (wanted != current) {
                    if (wanted) answer += static_cast<UInt>(UInt{1} << remaining);
                    return answer;
                }
            }
            return answer;
        }
    };

    explicit DynamicRangeXorBasis(std::vector<UInt> values, std::size_t block_size = W)
        : values_(std::move(values)), block_(block_size) {
        if (!block_) throw std::invalid_argument("DynamicRangeXorBasis block size");
        const std::size_t blocks = size() / block_ + (size() % block_ != 0);
        while (base_ < blocks) {
            if (base_ > tree_.max_size() / 4) throw std::length_error("DynamicRangeXorBasis size");
            base_ *= 2;
        }
        tree_.resize(base_ * 2);
        for (std::size_t i = 0; i < blocks; ++i) rebuild(i);
        for (std::size_t i = base_ - 1; i; --i) pull(i);
    }

    std::size_t size() const { return values_.size(); }
    UInt get(std::size_t i) const { return values_.at(i); }
    void set(std::size_t i, UInt x) {
        if (values_.at(i) == x) return;
        values_[i] = x;
        const std::size_t block_index = i / block_;
        rebuild(block_index);
        for (std::size_t p = (base_ + block_index) / 2; p; p /= 2) pull(p);
    }

    Basis query(std::size_t l, std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("DynamicRangeXorBasis range");
        Basis ans;
        const std::size_t first = l / block_ + (l % block_ != 0);
        const std::size_t last = r / block_;
        if (first >= last) {
            for (std::size_t i = l; i < r; ++i) ans.insert(values_[i]);
            ans.length_ = r - l;
            return ans;
        }
        for (std::size_t i = l; i < first * block_; ++i) ans.insert(values_[i]);
        for (std::size_t i = last * block_; i < r; ++i) ans.insert(values_[i]);
        for (std::size_t a = first + base_, b = last + base_; a < b; a /= 2, b /= 2) {
            if (a % 2) ans.join(tree_[a++]);
            if (b % 2) ans.join(tree_[--b]);
        }
        ans.length_ = r - l;
        return ans;
    }

private:
    std::vector<UInt> values_;
    std::size_t block_, base_ = 1;
    std::vector<Basis> tree_;

    void pull(std::size_t p) {
        tree_[p] = tree_[2 * p];
        tree_[p].join(tree_[2 * p + 1]);
    }

    void rebuild(std::size_t b) {
        Basis next;
        const std::size_t l = b * block_;
        const std::size_t length = (size() - l < block_) ? size() - l : block_;
        for (std::size_t i = l; i < l + length; ++i) next.insert(values_[i]);
        tree_[base_ + b] = next;
    }
};

} // namespace eez::daily
