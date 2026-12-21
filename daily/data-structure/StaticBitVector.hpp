#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticBitVector.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace eez::daily {

class StaticBitVector {
    std::size_t n_;
    std::vector<std::uint64_t> words_;
    std::vector<std::size_t> prefix_;

    static std::uint64_t mask(std::size_t n) {
        return n == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) - 1;
    }

public:
    explicit StaticBitVector(const std::vector<bool>& bits)
        : n_(bits.size()), words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size() + 1) {
        for (std::size_t i = 0; i < n_; ++i)
            if (bits[i]) words_[i / 64] |= std::uint64_t(1) << (i % 64);
        for (std::size_t i = 0; i < words_.size(); ++i)
            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);
    }

    std::size_t size() const { return n_; }
    bool get(std::size_t i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }

    std::size_t rank(std::size_t r, bool bit = true) const {
        assert(r <= n_);
        auto ones = prefix_[r / 64];
        if (r % 64) ones += std::popcount(words_[r / 64] & mask(r % 64));
        return bit ? ones : r - ones;
    }

    std::size_t select(std::size_t k, bool bit = true) const {
        if (k >= rank(n_, bit)) return n_;
        auto before = [&](std::size_t b) {
            const auto pos = b < words_.size() ? b * 64 : n_;
            return bit ? prefix_[b] : pos - prefix_[b];
        };
        std::size_t lo = 0, hi = words_.size();
        while (hi - lo > 1) {
            const auto m = lo + (hi - lo) / 2;
            if (before(m) <= k) lo = m; else hi = m;
        }
        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64, n_ - lo * 64));
        for (k -= before(lo); k; --k) w &= w - 1;
        return lo * 64 + std::countr_zero(w);
    }

    std::size_t next(std::size_t i, bool bit = true) const { return select(rank(i, bit), bit); }
};

} // namespace eez::daily
