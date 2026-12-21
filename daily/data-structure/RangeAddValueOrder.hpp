#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeAddValueOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeAddValueOrder.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class RangeAddValueOrder {
    using U = std::uint64_t;
    using I = std::int64_t;
    static constexpr U sign = U{1} << 63;
    static constexpr U umax = std::numeric_limits<U>::max();
    struct Block {
        std::vector<U> keys, sorted;
        U shift = 0;
        void sort_keys() {
            std::copy(keys.begin(), keys.end(), sorted.begin());
            std::sort(sorted.begin(), sorted.end());
        }
        void push() {
            for (auto& x : keys) x += shift;
            shift = 0;
        }
    };
    std::size_t n_, width_;
    std::vector<Block> blocks_;

    static U encode(I x) { return static_cast<U>(x) + sign; }
    static I decode(U x) {
        return x < sign ? std::numeric_limits<I>::min() + static_cast<I>(x)
                        : static_cast<I>(x - sign);
    }
    static std::size_t default_width(std::size_t n) {
        std::size_t s = 1;
        while (s < n / s) ++s;
        return s;
    }
    void check(std::size_t l, std::size_t r) const {
        if (l > r || r > n_) throw std::out_of_range("RangeAddValueOrder range");
    }

    // All actual updates were checked; the translated sorted keys keep their order
    // even when the cumulative (unsigned) block shift wraps around.
    template<bool Inclusive>
    static std::size_t bound(const Block& b, U value) {
        std::size_t lo = 0, hi = b.sorted.size();
        while (lo < hi) {
            const auto m = lo + (hi - lo) / 2;
            const U x = b.sorted[m] + b.shift;
            if (x < value || (Inclusive && x == value)) lo = m + 1;
            else hi = m;
        }
        return lo;
    }

    template<bool Inclusive>
    std::size_t count(std::size_t l, std::size_t r, U value) const {
        std::size_t answer = 0;
        while (l < r) {
            const auto& b = blocks_[l / width_];
            const auto at = l % width_;
            const auto len = std::min(r - l, b.keys.size() - at);
            if (at == 0 && len == b.keys.size()) answer += bound<Inclusive>(b, value);
            else for (std::size_t j = at; j < at + len; ++j) {
                const U x = b.keys[j] + b.shift;
                answer += x < value || (Inclusive && x == value);
            }
            l += len;
        }
        return answer;
    }

public:
    explicit RangeAddValueOrder(const std::vector<I>& values, std::size_t block_size = 0)
        : n_(values.size()), width_(block_size ? block_size : default_width(n_)) {
        for (std::size_t l = 0; l < n_;) {
            const auto len = std::min(n_ - l, width_);
            auto& b = blocks_.emplace_back();
            b.keys.reserve(len);
            b.sorted.resize(len);
            for (std::size_t j = 0; j < len; ++j) b.keys.push_back(encode(values[l + j]));
            b.sort_keys();
            l += len;
        }
    }
    std::size_t size() const { return n_; }
    I get(std::size_t i) const {
        if (i >= n_) throw std::out_of_range("RangeAddValueOrder index");
        const auto& b = blocks_[i / width_];
        return decode(b.keys[i % width_] + b.shift);
    }

    // If even one value would overflow int64_t, leave the whole array unchanged.
    void add(std::size_t l, std::size_t r, I delta) {
        check(l, r);
        if (delta == 0) return;
        const U shift = static_cast<U>(delta);
        const auto fits = [delta, shift](U x) {
            return delta > 0 ? x <= umax - shift : x >= U{0} - shift;
        };
        for (auto i = l; i < r;) {
            const auto& b = blocks_[i / width_];
            const auto at = i % width_, len = std::min(r - i, b.keys.size() - at);
            if (at == 0 && len == b.keys.size()) {
                if (!fits((delta > 0 ? b.sorted.back() : b.sorted.front()) + b.shift))
                    throw std::overflow_error("RangeAddValueOrder overflow");
            } else {
                for (std::size_t j = at; j < at + len; ++j)
                    if (!fits(b.keys[j] + b.shift))
                        throw std::overflow_error("RangeAddValueOrder overflow");
            }
            i += len;
        }
        while (l < r) {
            auto& b = blocks_[l / width_];
            const auto at = l % width_, len = std::min(r - l, b.keys.size() - at);
            if (at == 0 && len == b.keys.size()) b.shift += shift;
            else {
                b.push();
                for (std::size_t j = at; j < at + len; ++j) b.keys[j] += shift;
                b.sort_keys();
            }
            l += len;
        }
    }

    std::size_t count_less(std::size_t l, std::size_t r, I value) const {
        check(l, r);
        return count<false>(l, r, encode(value));
    }

    std::size_t count_band(std::size_t l, std::size_t r, I low, I high) const {
        check(l, r);
        if (low > high) return 0;
        return count<true>(l, r, encode(high)) - count<false>(l, r, encode(low));
    }

    std::optional<I> kth(std::size_t l, std::size_t r, std::size_t k) const {
        check(l, r);
        if (k >= r - l) return std::nullopt;
        U low = 0, high = umax;
        while (low < high) {
            const U m = low + (high - low) / 2;
            if (count<true>(l, r, m) > k) high = m;
            else low = m + 1;
        }
        return decode(low);
    }

    std::optional<std::size_t> first_in_band(std::size_t l, std::size_t r, I low, I high) const {
        check(l, r);
        if (low > high) return std::nullopt;
        const U lo = encode(low), hi = encode(high);
        while (l < r) {
            const auto& b = blocks_[l / width_];
            const auto at = l % width_, len = std::min(r - l, b.keys.size() - at);
            if (at != 0 || len != b.keys.size() || bound<false>(b, lo) != bound<true>(b, hi))
                for (std::size_t j = at; j < at + len; ++j) {
                    const U x = b.keys[j] + b.shift;
                    if (lo <= x && x <= hi) return l + (j - at);
                }
            l += len;
        }
        return std::nullopt;
    }
};

} // namespace eez::daily
