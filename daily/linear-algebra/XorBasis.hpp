#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/XorBasis.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/XorBasis.hpp.html

#include <array>
#include <cassert>
#include <concepts>
#include <cstdint>
#include <limits>
#include <optional>
#include <type_traits>

namespace eez::daily {

template<std::unsigned_integral Word = std::uint64_t>
    requires (!std::same_as<Word, bool> && std::same_as<Word, std::remove_cv_t<Word>>)
class XorBasis {
    static constexpr int bits = std::numeric_limits<Word>::digits;
    std::array<Word, bits> pivot{};
    std::array<int, bits> inserted{};
    int count = 0;

    static bool bit(Word x, int k) { return (x >> k) & Word(1); }

public:
    int rank() const { return count; }

    bool insert(Word x) {
        for (int i = bits; i-- > 0;) if (bit(x, i)) {
            if (pivot[i]) x ^= pivot[i];
            else {
                pivot[i] = x;
                inserted[count++] = i;
                return true;
            }
        }
        return false;
    }
    Word minimum(Word offset = 0) const {
        for (int i = bits; i-- > 0;)
            if (bit(offset, i)) offset ^= pivot[i];
        return offset;
    }
    Word maximum(Word offset = 0) const {
        for (int i = bits; i-- > 0;)
            if (!bit(offset, i)) offset ^= pivot[i];
        return offset;
    }
    bool contains(Word x) const { return minimum(x) == 0; }

    // k is the zero-based index of a distinct value in offset XOR span.
    std::optional<Word> kth(Word offset, Word k) const {
        if (count < bits && (k >> count) != 0) return std::nullopt;
        int r = count;
        for (int i = bits; i-- > 0;) if (pivot[i]) {
            // After assigning higher pivots, this pivot splits the remaining
            // values equally into the 0-bit and 1-bit halves.
            if (bit(offset, i) != bit(k, --r)) offset ^= pivot[i];
        }
        return offset;
    }

    // Tokens denote depths on the current history (not discarded branches).
    int snapshot() const { return count; }
    void rollback(int token) {
        assert(0 <= token && token <= count);
        while (count > token) pivot[inserted[--count]] = 0;
    }
};

} // namespace eez::daily
