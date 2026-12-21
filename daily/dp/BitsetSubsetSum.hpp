#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BitsetSubsetSum.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/BitsetSubsetSum.hpp.html

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class BitsetSubsetSum {
    using U = std::uint64_t;
    using Size = std::size_t;
    struct Step { Size from, id; };
    Size limit_, count_ = 0;
    std::vector<U> bits_;
    std::vector<Step> via_;

public:
    explicit BitsetSubsetSum(Size limit, bool keep_witness = false)
        : limit_(limit), bits_(limit / 64 + 1) {
        if (keep_witness) {
            if (limit >= via_.max_size()) throw std::length_error("subset-sum witness table too large");
            via_.resize(limit + 1);
        }
        bits_[0] = 1;
    }

    Size limit() const { return limit_; }
    bool possible(Size sum) const { return sum <= limit_ && (bits_[sum / 64] >> (sum % 64) & 1); }

    Size add(Size weight) {
        if (count_ == std::numeric_limits<Size>::max()) throw std::length_error("too many weights");
        const auto id = count_++;
        if (!weight || weight > limit_) return id;
        const Size whole = weight / 64, rem = weight % 64;
        for (Size j = bits_.size(); j > whole;) {
            --j;
            U shift = bits_[j - whole] << rem;
            if (rem && j > whole) shift |= bits_[j - whole - 1] >> (64 - rem);
            if (j + 1 == bits_.size()) shift &= ~U{0} >> (63 - limit_ % 64);
            if (!via_.empty()) for (U x = shift & ~bits_[j]; x; x &= x - 1) {
                const Size sum = 64 * j + std::countr_zero(x);
                via_[sum] = {sum - weight, id};
            }
            bits_[j] |= shift;
        }
        return id;
    }

    std::optional<std::vector<Size>> witness(Size sum) const {
        if (via_.empty()) throw std::logic_error("witness storage is disabled");
        if (!possible(sum)) return std::nullopt;
        std::vector<Size> ids;
        while (sum) {
            ids.push_back(via_[sum].id);
            sum = via_[sum].from;
        }
        // Each predecessor existed before its successor's item was inserted.
        std::reverse(ids.begin(), ids.end());
        return ids;
    }
};

}  // namespace eez::daily
