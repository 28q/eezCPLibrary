#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/WaveletMatrix.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletMatrix.hpp.html
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class WaveletMatrix {
    struct Level {
        std::vector<std::size_t> zeros;
        std::size_t split;
    };
    std::vector<T> values_;
    std::vector<Level> levels_;
    std::size_t n_;

    std::size_t id(const T& x) const {
        return std::lower_bound(values_.begin(), values_.end(), x) - values_.begin();
    }

    void validate(std::size_t l, std::size_t r) const {
        assert(l <= r && r <= n_);
        (void)l;
        (void)r;
    }

public:
    explicit WaveletMatrix(const std::vector<T>& a) : values_(a), n_(a.size()) {
        std::sort(values_.begin(), values_.end());
        values_.erase(std::unique(values_.begin(), values_.end(),
                                  [](const T& x, const T& y) { return !(x < y) && !(y < x); }),
                      values_.end());
        if (values_.size() <= 1) return;
        std::vector<std::size_t> ids(n_), next(n_);
        for (std::size_t i = 0; i < n_; ++i) ids[i] = id(a[i]);
        for (auto bit = std::bit_width(values_.size() - 1); bit-- > 0;) {
            std::vector<std::size_t> z(n_ + 1);
            for (std::size_t i = 0; i < n_; ++i)
                z[i + 1] = z[i] + (((ids[i] >> bit) & 1) == 0);
            const auto split = z.back();
            std::size_t lo = 0, hi = split;
            for (auto x : ids) next[((x >> bit) & 1) ? hi++ : lo++] = x;
            ids.swap(next);
            levels_.push_back({std::move(z), split});
        }
    }

    std::size_t size() const noexcept { return n_; }

    T kth(std::size_t l, std::size_t r, std::size_t k) const {
        validate(l, r);
        assert(k < r - l);
        std::size_t code = 0;
        for (const auto& [z, split] : levels_) {
            const auto zl = z[l], zr = z[r], count = zr - zl;
            code <<= 1;
            if (k < count) {
                l = zl;
                r = zr;
            } else {
                k -= count;
                code |= 1;
                l = split + (l - zl);
                r = split + (r - zr);
            }
        }
        return values_[code];
    }

private:
    std::size_t less_id(std::size_t l, std::size_t r, std::size_t bound) const {
        if (bound >= values_.size()) return r - l;
        std::size_t answer = 0, bit = levels_.size();
        for (const auto& [z, split] : levels_) {
            const auto zl = z[l], zr = z[r];
            if ((bound >> --bit) & 1) {
                answer += zr - zl;
                l = split + (l - zl);
                r = split + (r - zr);
            } else {
                l = zl;
                r = zr;
            }
        }
        return answer;
    }

public:
    std::size_t count_less(std::size_t l, std::size_t r, const T& x) const {
        validate(l, r);
        return less_id(l, r, id(x));
    }

    std::size_t count(std::size_t l, std::size_t r, const T& x) const {
        validate(l, r);
        const auto b = id(x);
        if (b == values_.size() || x < values_[b]) return 0;
        return less_id(l, r, b + 1) - less_id(l, r, b);
    }

    std::size_t count(std::size_t l, std::size_t r, const T& lo, const T& hi) const {
        validate(l, r);
        assert(!(hi < lo));
        return less_id(l, r, id(hi)) - less_id(l, r, id(lo));
    }

    std::optional<T> predecessor(std::size_t l, std::size_t r, const T& x) const {
        const auto k = count_less(l, r, x);
        return k ? std::optional<T>(kth(l, r, k - 1)) : std::nullopt;
    }

    std::optional<T> successor(std::size_t l, std::size_t r, const T& x) const {
        const auto k = count_less(l, r, x);
        return k < r - l ? std::optional<T>(kth(l, r, k)) : std::nullopt;
    }
};

} // namespace eez::daily
