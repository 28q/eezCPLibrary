#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinaryFieldAffinePlan.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BinaryFieldAffinePlan.hpp.html
#include "BinaryExtensionField.hpp"
#include "../linear-algebra/AffineXorMap.hpp"
#include <array>
#include <bit>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Compile c + sum_i a[i] * x^(2^i) into an affine XOR map in polynomial coordinates.
class BinaryFieldAffinePlan {
public:
    using Word = BinaryExtensionField::Word;

private:
    AffineXorMap map_;
    std::array<Word, 64> pivot_{}, source_{};
    std::vector<Word> kernel_;

    static AffineXorMap compile(const BinaryExtensionField& f, std::span<const Word> a, Word c) {
        const unsigned b = f.degree();
        std::vector<Word> folded(b), columns(b);
        // Frobenius^b is the identity. Check each coefficient even if it will cancel.
        for (std::size_t i = 0; i < a.size(); ++i) {
            auto& slot = folded[i % b];
            slot = f.add(slot, a[i]);
        }
        std::size_t terms = folded.size();
        while (terms && !folded[terms - 1]) --terms;
        for (unsigned j = 0; j < b; ++j) {
            Word x = Word{1} << j;
            for (std::size_t i = 0; i < terms; ++i) {
                if (folded[i]) columns[j] ^= f.multiply(folded[i], x);
                if (i + 1 < terms) x = f.multiply(x, x);
            }
        }
        return AffineXorMap(std::move(columns), c);
    }

public:
    BinaryFieldAffinePlan(const BinaryExtensionField& field, std::span<const Word> a, Word c = 0)
        : map_(compile(field, a, c)) {
        for (std::size_t i = 0; i < map_.width(); ++i) {
            Word y = map_.columns()[i], s = Word{1} << i;
            while (y) {
                const auto p = std::bit_width(y) - 1;
                if (!pivot_[p]) { pivot_[p] = y; source_[p] = s; break; }
                y ^= pivot_[p];
                s ^= source_[p];
            }
            if (!y) kernel_.push_back(s); // Bit i is new, so the relations are independent.
        }
    }

    const AffineXorMap& affine_map() const { return map_; }
    Word apply(Word x) const { return map_.apply(x); }
    std::size_t rank() const { return map_.width() - kernel_.size(); }
    std::span<const Word> kernel_basis() const { return kernel_; }

    // All x with L(x)=y are one_preimage(y) XOR span(kernel_basis()).
    std::optional<Word> one_preimage(Word y) const {
        if (map_.width() < 64 && (y >> map_.width()))
            throw std::out_of_range("binary affine target outside field");
        y ^= map_.offset();
        Word x = 0;
        while (y) {
            const auto p = std::bit_width(y) - 1;
            if (!pivot_[p]) return std::nullopt;
            y ^= pivot_[p];
            x ^= source_[p];
        }
        return x;
    }
};

} // namespace eez::daily
