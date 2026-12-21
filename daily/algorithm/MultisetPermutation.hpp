#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MultisetPermutation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MultisetPermutation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

struct CappedPermutationCount {
    std::uint64_t value;
    bool exceeds; // true iff the exact result is strictly larger than the cap
};

template<class T, class Less = std::less<T>>
class MultisetPermutation {
    using U = std::uint64_t;
    using Size = std::size_t;
    static constexpr U max = std::numeric_limits<U>::max();
    Less less_;
    std::vector<T> keys_;
    std::vector<Size> counts_;
    Size n_;

    static CappedPermutationCount ways(const std::vector<Size>& counts, U cap) {
        if (!cap) return {0, true};
        U result = 1;
        Size seen = 0;
        for (const auto c : counts) {
            const auto n = seen + c, k = std::min(c, seen);
            const auto limit = cap / result;
            U comb = 1;
            for (Size i = 1; i <= k; ++i) {
                const auto num = n - i + 1, g = std::gcd(num, i);
                // After cancellation, the remaining denominator divides the previous binomial.
                comb /= i / g;
                if (comb > limit / (num / g)) return {cap, true};
                comb *= num / g;
            }
            result *= comb;
            seen = n;
        }
        return {result, false};
    }

public:
    explicit MultisetPermutation(std::vector<T> pool, Less less = {})
        : less_(std::move(less)), n_(pool.size()) {
        std::sort(pool.begin(), pool.end(), less_);
        for (auto&& x : pool) {
            if (keys_.empty() || less_(keys_.back(), x)) {
                keys_.push_back(std::move(x));
                counts_.push_back(1);
            } else ++counts_.back();
        }
    }

    CappedPermutationCount count(U cap = max) const { return ways(counts_, cap); }

    std::optional<std::vector<T>> kth(U k) const {
        auto counts = counts_;
        std::vector<T> out;
        out.reserve(n_);
        while (out.size() < n_) {
            bool found = false;
            for (Size j = 0; j < keys_.size(); ++j) {
                if (!counts[j]) continue;
                --counts[j];
                const auto block = ways(counts, k);
                if (block.exceeds) {
                    out.push_back(keys_[j]);
                    found = true;
                    break;
                }
                k -= block.value;
                ++counts[j];
            }
            if (!found) return std::nullopt;
        }
        if (k) return std::nullopt; // empty pool also has exactly one permutation
        return out;
    }

    template<class Seq>
    std::optional<CappedPermutationCount> rank(const Seq& seq, U cap = max) const {
        if (seq.size() != n_) return std::nullopt;
        auto counts = counts_;
        CappedPermutationCount out{0, false};
        for (const auto& x : seq) {
            const auto it = std::lower_bound(keys_.begin(), keys_.end(), x, less_);
            if (it == keys_.end() || less_(x, *it)) return std::nullopt;
            const auto i = static_cast<Size>(it - keys_.begin());
            if (!counts[i]) return std::nullopt;
            for (Size j = 0; !out.exceeds && j < i; ++j) {
                if (!counts[j]) continue;
                --counts[j];
                const auto block = ways(counts, cap - out.value);
                ++counts[j];
                out.value += block.value;
                out.exceeds = block.exceeds;
            }
            --counts[i];
        }
        return out;
    }
};

} // namespace eez::daily
