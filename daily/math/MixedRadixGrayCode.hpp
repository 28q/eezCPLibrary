#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/MixedRadixGrayCode.hpp
// https://28q.github.io/eezCPLibrary/daily/math/MixedRadixGrayCode.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class MixedRadixGrayCode {
    using U=std::uint64_t;
    static constexpr U max=std::numeric_limits<U>::max();
    std::vector<U> radices_;
    std::vector<std::optional<U>> prefix_;

public:
    struct Step { std::size_t index; U before,after; };

    class Cursor {
        struct Axis { std::size_t index; U last; bool up; };
        std::vector<U> digits_;
        std::vector<Axis> axes_;
        std::vector<std::size_t> focus_;

        explicit Cursor(std::span<const U> radices):digits_(radices.size()) {
            for (std::size_t i=0;i<radices.size();++i)
                if (radices[i]>1) axes_.push_back({i,radices[i]-1,true});
            focus_.resize(axes_.size()+1);
            std::iota(focus_.begin(),focus_.end(),std::size_t{0});
        }
        friend class MixedRadixGrayCode;

    public:
        const auto& digits() const noexcept { return digits_; }

        // The current all-zero tuple is available before the first call to next().
        std::optional<Step> next() {
            const auto j=focus_.front();
            if (j==axes_.size()) return std::nullopt;
            focus_.front()=0;
            auto& axis=axes_[j];
            auto& cell=digits_[axis.index];
            const U old=cell;
            if (axis.up) ++cell;
            else --cell;
            if (!cell||cell==axis.last) {
                axis.up=!axis.up;
                focus_[j]=focus_[j+1];
                focus_[j+1]=j+1;
            }
            return Step{axis.index,old,cell};
        }
    };

    explicit MixedRadixGrayCode(std::vector<U> radices):radices_(std::move(radices)) {
        prefix_.reserve(radices_.size()+1);
        prefix_.push_back(1);
        for (const auto r:radices_) {
            if (!r) throw std::invalid_argument("mixed radix must be positive");
            const auto p=prefix_.back();
            if (p&&*p<=max/r) prefix_.push_back(*p*r);
            else prefix_.push_back(std::nullopt);
        }
    }

    const auto& radices() const noexcept { return radices_; }
    std::optional<U> size() const noexcept { return prefix_.back(); }
    Cursor cursor() const { return Cursor(radices_); }

    // Coordinate zero is the fastest axis in the reflected order.
    std::optional<std::vector<U>> kth(U k) const {
        if (size()&&k>=*size()) return std::nullopt;
        std::vector<U> digits(radices_.size());
        for (std::size_t i=digits.size();i-->0;) {
            if (!prefix_[i]) continue; // This axis is still in its first block.
            const U stride=*prefix_[i];
            const U digit=k/stride,position=k%stride;
            digits[i]=digit;
            k=digit%2?stride-1-position:position;
        }
        return digits;
    }

    // Empty if the tuple is invalid or its rank is not representable in uint64_t.
    std::optional<U> rank_of(std::span<const U> digits) const {
        if (digits.size()!=radices_.size()) return std::nullopt;
        U rank=0;
        for (std::size_t i=0;i<digits.size();++i) {
            const auto digit=digits[i];
            if (digit>=radices_[i]) return std::nullopt;
            if (!digit) continue;
            if (!prefix_[i]) return std::nullopt;
            const U stride=*prefix_[i];
            const U position=digit%2?stride-1-rank:rank;
            if (digit>(max-position)/stride) return std::nullopt;
            rank=digit*stride+position;
        }
        return rank;
    }
};

} // namespace eez::daily
