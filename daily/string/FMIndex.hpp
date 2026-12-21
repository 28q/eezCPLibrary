#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/FMIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/FMIndex.hpp.html
#include "../data-structure/StaticBitVector.hpp"
#include "SuffixIndex.hpp"
#include <array>
#include <cstddef>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class FMIndex {
    struct Level {
        StaticBitVector bits;
        std::size_t zeros;
        std::size_t step(std::size_t row, bool bit) const {
            return (bit ? zeros : 0) + bits.rank(row, bit);
        }
    };
    std::array<std::size_t, 257> less_{};
    std::vector<Level> levels_;
    StaticBitVector sampled_{std::vector<bool>{}};
    std::vector<std::size_t> values_;
    std::size_t n_;

    std::size_t rank(unsigned c, std::size_t r) const {
        std::size_t l = 0;
        unsigned bit = 9;
        for (const auto& level : levels_) {
            const bool b = (c >> --bit) & 1;
            l = level.step(l, b);
            r = level.step(r, b);
        }
        return r - l;
    }
    std::size_t lf(std::size_t row) const {
        unsigned c = 0;
        std::size_t first = 0;
        for (const auto& level : levels_) {
            const bool b = level.bits.get(row);
            c = c * 2 + b;
            first = level.step(first, b);
            row = level.step(row, b);
        }
        return less_[c] + (row - first);
    }
public:
    // An implicit distinct sentinel is smaller than every possible byte.
    explicit FMIndex(std::string_view s, std::size_t period = 32) : n_(s.size()) {
        if (!period) throw std::invalid_argument("FM sample period must be positive");
        const SuffixIndex sa(s);
        std::vector<unsigned short> a(n_ + 1), next(n_ + 1);
        std::vector<bool> marks(n_ + 1), bits(n_ + 1);
        const auto set = [&](std::size_t row, std::size_t pos) {
            a[row] = pos ? static_cast<unsigned char>(s[pos - 1]) + 1u : 0u;
            ++less_[a[row]];
            if (pos % period == 0) {
                marks[row] = true;
                values_.push_back(pos);
            }
        };
        set(0, n_);
        const auto order = sa.suffix_array();
        for (std::size_t i = 0; i < n_; ++i) set(i + 1, order[i]);
        sampled_ = StaticBitVector(marks);
        for (std::size_t sum = 0; auto& c : less_) {
            const auto count = c;
            c = sum;
            sum += count;
        }
        levels_.reserve(9);
        for (unsigned bit = 9; bit-- > 0;) {
            std::size_t z = 0;
            for (std::size_t i = 0; i < a.size(); ++i) {
                bits[i] = (a[i] >> bit) & 1;
                z += !bits[i];
            }
            levels_.push_back({StaticBitVector(bits), z});
            for (std::size_t i = 0, l = 0, r = z; i < a.size(); ++i)
                next[bits[i] ? r++ : l++] = a[i];
            a.swap(next);
        }
    }
    std::size_t size() const { return n_; }
    std::pair<std::size_t, std::size_t> interval(std::string_view p) const {
        std::size_t l = 0, r = n_ + 1;
        for (std::size_t i = p.size(); i > 0 && l < r; --i) {
            const unsigned c = static_cast<unsigned char>(p[i - 1]) + 1u;
            l = less_[c] + rank(c, l);
            r = less_[c] + rank(c, r);
        }
        return {l, r};
    }
    std::size_t count(std::string_view p) const {
        const auto [l, r] = interval(p);
        return r - l;
    }
    std::size_t locate(std::size_t row) const {
        if (row > n_) throw std::out_of_range("FM row outside index");
        std::size_t delta = 0;
        while (!sampled_.get(row)) {
            row = lf(row);
            ++delta;
        }
        return values_[sampled_.rank(row)] + delta;
    }
    std::vector<std::size_t> occurrences(std::string_view p) const {
        const auto [l, r] = interval(p);
        std::vector<std::size_t> out;
        out.reserve(r - l);
        for (auto row = l; row < r; ++row) out.push_back(locate(row));
        return out;
    }
};

} // namespace eez::daily
