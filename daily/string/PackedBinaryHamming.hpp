#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PackedBinaryHamming.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PackedBinaryHamming.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

class PackedBinaryHamming {
    using U = std::uint64_t;
    std::size_t n_;
    std::vector<U> a_;
    void check(std::size_t p, std::size_t len) const {
        if (p > n_ || len > n_ - p) throw std::out_of_range("packed binary substring");
    }
    U block(std::size_t p) const {
        const std::size_t i = p / 64;
        const auto offset = p % 64;
        const auto hi = offset && i + 1 < a_.size() ? a_[i + 1] << (64 - offset) : U{0};
        return (a_[i] >> offset) | hi;
    }
    template<class Visit>
    void scan(std::size_t l, const PackedBinaryHamming& other, std::size_t r, std::size_t len,
              Visit visit) const {
        check(l, len);
        other.check(r, len);
        for (std::size_t at = 0; at < len;) {
            const std::size_t take = std::min<std::size_t>(len - at, 64);
            U diff = block(l + at) ^ other.block(r + at);
            if (take != 64) diff &= (U{1} << take) - 1;
            if (diff && !visit(at, diff)) return;
            at += take;
        }
    }
public:
    explicit PackedBinaryHamming(std::size_t n, bool bit = false)
        : n_(n), a_(n / 64 + (n % 64 != 0), bit ? ~U{0} : U{0}) {}
    explicit PackedBinaryHamming(std::string_view s) : PackedBinaryHamming(s.size()) {
        for (std::size_t i = 0; i < s.size(); ++i)
            if (s[i] == '1') set(i, true);
            else if (s[i] != '0') throw std::invalid_argument("expected binary digit");
    }
    std::size_t size() const { return n_; }
    bool get(std::size_t p) const { check(p, 1); return (a_[p / 64] >> (p % 64)) & 1; }
    void set(std::size_t p, bool bit) {
        check(p, 1);
        U& x = a_[p / 64];
        const U mask = U{1} << (p % 64);
        if (bit) x |= mask;
        else x &= ~mask;
    }
    void flip(std::size_t p) { check(p, 1); a_[p / 64] ^= U{1} << (p % 64); }
    std::size_t distance(std::size_t l, const PackedBinaryHamming& other, std::size_t r,
                         std::size_t len) const {
        std::size_t sum = 0;
        scan(l, other, r, len, [&](std::size_t, U x) { sum += std::popcount(x); return true; });
        return sum;
    }
    std::optional<std::size_t> first_mismatch(std::size_t l, const PackedBinaryHamming& other,
                                               std::size_t r, std::size_t len) const {
        std::optional<std::size_t> result;
        scan(l, other, r, len, [&](std::size_t i, U x) { result = i + std::countr_zero(x); return false; });
        return result;
    }
    std::vector<std::size_t> mismatches(std::size_t l, const PackedBinaryHamming& other,
                                       std::size_t r, std::size_t len) const {
        std::vector<std::size_t> result;
        scan(l, other, r, len, [&](std::size_t i, U x) {
            while (x) { result.push_back(i + std::countr_zero(x)); x &= x - 1; }
            return true;
        });
        return result;
    }
};

} // namespace eez::daily
