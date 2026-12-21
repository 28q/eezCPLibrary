#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AffineXorIntersection.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorIntersection.hpp.html
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <type_traits>
#include <variant>
#include <vector>

namespace eez::daily {

template<class Word = std::uint64_t>
class AffineXorIntersection {
    static_assert(std::is_integral_v<Word> && std::is_unsigned_v<Word> && !std::is_same_v<Word, bool>);
    static constexpr int width = std::numeric_limits<Word>::digits;
    static_assert(width == 8 || width == 16 || width == 32 || width == 64);

    struct Row { Word value = 0, left = 0; };
    std::array<Row, width> pivots_{};
    std::vector<Word> directions_;

    static Word bit(int i) { return Word(Word(1) << i); }
    static int head(Word x) { return std::bit_width(x) - 1; }

public:
    struct Hit { Word origin; };
    struct Disjoint { Word parity_mask; };
    using Answer = std::variant<Hit, Disjoint>;

    AffineXorIntersection(std::span<const Word> u, std::span<const Word> v) {
        std::array<Word, width> intersection{};
        const auto insert = [&](Row row) {
            while (row.value) {
                const int h = head(row.value);
                if (!pivots_[h].value) { pivots_[h] = row; return; }
                row.value ^= pivots_[h].value;
                row.left ^= pivots_[h].left;
            }
            // A kernel relation of the combined generators yields a common direction.
            while (row.left) {
                const int h = head(row.left);
                if (!intersection[h]) { intersection[h] = row.left; return; }
                row.left ^= intersection[h];
            }
        };
        for (Word x : u) insert({x, x});
        for (Word x : v) insert({x, 0});
        for (Word x : intersection) if (x) directions_.push_back(x);
    }

    std::span<const Word> directions() const { return directions_; }

    Answer query(Word a, Word b) const {
        Word residual = a ^ b, left = 0;
        for (int h = width; h-- > 0;) {
            const auto& pivot = pivots_[h];
            if ((residual & bit(h)) && pivot.value) {
                residual ^= pivot.value;
                left ^= pivot.left;
            }
        }
        if (!residual) return Hit{Word(a ^ left)};

        // Pick a nonpivot residual bit, then satisfy pivot equations bottom-up.
        const int r = std::countr_zero(residual);
        Word mask = bit(r);
        for (int h = r + 1; h < width; ++h)
            if (std::popcount(Word(mask & pivots_[h].value)) % 2) mask |= bit(h);
        return Disjoint{mask};
    }
};

} // namespace eez::daily
