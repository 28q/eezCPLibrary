#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/Nimber64.hpp
// https://28q.github.io/eezCPLibrary/daily/math/Nimber64.hpp.html
#include <array>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace eez::daily {
namespace nimber64_detail {
using U = std::uint64_t;

template<unsigned W>
constexpr U small(U a, U b) {
    if constexpr (W == 1) return a & b;
    else {
        constexpr unsigned h = W / 2;
        constexpr U mask = (U(1) << h) - 1;
        const U a0 = a & mask, a1 = a >> h, b0 = b & mask, b1 = b >> h;
        const U p00 = small<h>(a0, b0), p11 = small<h>(a1, b1);
        const U cross = small<h>(a0 ^ a1, b0 ^ b1) ^ p00;
        return (p00 ^ small<h>(p11, U(1) << (h - 1))) ^ (cross << h);
    }
}

class Tables {
    std::array<std::array<std::uint8_t, 256>, 256> product8_{};
    std::array<std::array<std::uint16_t, 256>, 2> scale16_{};
    std::array<std::array<std::uint32_t, 256>, 4> scale32_{};

    template<unsigned W>
    U scale(U a) const {
        if constexpr (W == 8) return product8_[a][128];
        if constexpr (W == 16) return scale16_[0][a & 255] ^ scale16_[1][a >> 8];
        if constexpr (W == 32) {
            U r = 0;
            for (unsigned i = 0; i < 4; ++i) r ^= scale32_[i][(a >> (8 * i)) & 255];
            return r;
        }
    }

public:
    template<unsigned W>
    U multiply(U a, U b) const {
        if constexpr (W == 8) return product8_[a][b];
        else {
            constexpr unsigned h = W / 2;
            constexpr U mask = (U(1) << h) - 1;
            const U a0 = a & mask, a1 = a >> h, b0 = b & mask, b1 = b >> h;
            const U p00 = multiply<h>(a0, b0), p11 = multiply<h>(a1, b1);
            const U cross = multiply<h>(a0 ^ a1, b0 ^ b1) ^ p00;
            return (p00 ^ scale<h>(p11)) ^ (cross << h);
        }
    }

    Tables() {
        // Both byte dimensions are XOR-linear; only 64 basis products need recursion.
        for (unsigned i = 0; i < 8; ++i)
            for (unsigned j = 0; j < 8; ++j)
                product8_[1U << i][1U << j] = small<8>(1U << i, 1U << j);
        for (unsigned a = 1; a < 256; ++a) {
            const unsigned lo = a & -a;
            if (a != lo)
                for (unsigned b = 1; b < 256; b *= 2)
                    product8_[a][b] = product8_[a ^ lo][b] ^ product8_[lo][b];
            for (unsigned b = 1; b < 256; ++b) {
                const unsigned bit = b & -b;
                if (b != bit) product8_[a][b] = product8_[a][b ^ bit] ^ product8_[a][bit];
            }
        }
        for (unsigned i = 0; i < 2; ++i)
            for (U x = 0; x < 256; ++x) scale16_[i][x] = multiply<16>(x << (8 * i), U(1) << 15);
        for (unsigned i = 0; i < 4; ++i)
            for (U x = 0; x < 256; ++x) scale32_[i][x] = multiply<32>(x << (8 * i), U(1) << 31);
    }
};
} // namespace nimber64_detail

inline std::uint64_t nim_product_64(std::uint64_t a, std::uint64_t b) {
    static const nimber64_detail::Tables table;
    return table.multiply<64>(a, b);
}

class Nimber64 {
    std::uint64_t value_;

public:
    constexpr explicit Nimber64(std::uint64_t value = 0) : value_(value) {}
    constexpr std::uint64_t value() const { return value_; }
    friend constexpr bool operator==(Nimber64, Nimber64) = default;
    friend constexpr Nimber64 operator+(Nimber64 a, Nimber64 b) { return Nimber64(a.value_ ^ b.value_); }
    friend constexpr Nimber64 operator-(Nimber64 a, Nimber64 b) { return a + b; }
    friend Nimber64 operator*(Nimber64 a, Nimber64 b) { return Nimber64(nim_product_64(a.value_, b.value_)); }
    Nimber64 pow(std::uint64_t n) const {
        Nimber64 r(1), b = *this;
        while (n) {
            if (n & 1) r = r * b;
            n >>= 1;
            if (n) b = b * b;
        }
        return r;
    }
    Nimber64 inv() const {
        if (!value_) throw std::domain_error("cannot invert zero nimber");
        return pow(std::numeric_limits<std::uint64_t>::max() - 1);
    }
    friend Nimber64 operator/(Nimber64 a, Nimber64 b) { return a * b.inv(); }
};
} // namespace eez::daily
