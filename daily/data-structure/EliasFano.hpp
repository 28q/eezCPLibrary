#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/EliasFano.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/EliasFano.hpp.html
#include "StaticBitVector.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class EliasFano {
    using S = std::size_t;
    using U = std::uint64_t;
    S n_ = 0, width_ = 0;
    U first_ = 0, last_ = 0, mask_ = 0;
    std::vector<U> low_;
    std::optional<StaticBitVector> high_;

    U low(S i) const {
        if (!width_) return 0;
        const S bit = i * width_, p = bit / 64, shift = bit % 64;
        U x = low_[p] >> shift;
        if (shift + width_ > 64) x |= low_[p+1] << (64-shift);
        return x & mask_;
    }
    S bound(U key,bool upper) const {
        if (!n_ || key < first_) return 0;
        if (key > last_) return n_;
        const U x = key-first_, suffix = x&mask_;
        const S q = static_cast<S>(x>>width_);
        S l = q ? high_->select(q-1,false)-(q-1) : 0;
        S r = high_->select(q,false)-q;
        while(l<r) {
            const S m = l+(r-l)/2;
            if (upper ? low(m)<=suffix : low(m)<suffix) l=m+1;
            else r=m;
        }
        return l;
    }

public:
    explicit EliasFano(const std::vector<U>& values) : n_(values.size()) {
        if (values.empty()) return;
        if (!std::is_sorted(values.begin(),values.end()))
            throw std::invalid_argument("EliasFano requires sorted input");
        first_=values.front(); last_=values.back();
        const U ratio=(last_-first_)/n_;
        if (ratio) width_=std::bit_width(ratio)-1;
        mask_=(U(1)<<width_)-1;
        const U largest=(last_-first_)>>width_;
        if (largest >= std::numeric_limits<S>::max()-n_)
            throw std::length_error("EliasFano high bits");
        std::vector<bool> h(n_+static_cast<S>(largest)+1);
        if (width_ && n_>std::numeric_limits<S>::max()/width_)
            throw std::length_error("EliasFano low bits");
        const S count=n_*width_;
        low_.resize(count/64+(count%64!=0));
        for (S i=0;i<n_;++i) {
            const U x=values[i]-first_;
            h[static_cast<S>(x>>width_)+i]=true;
            if (width_) {
                const S bit=i*width_, p=bit/64, shift=bit%64;
                low_[p]|=(x&mask_)<<shift;
                if (shift+width_>64) low_[p+1]|=(x&mask_)>>(64-shift);
            }
        }
        high_.emplace(h);
    }
    S size() const { return n_; }
    U at(S i) const {
        if(i>=n_)throw std::out_of_range("EliasFano index");
        const U high=static_cast<U>(high_->select(i)-i);
        return first_+((high<<width_)|low(i));
    }
    S lower_bound(U key) const { return bound(key,false); }
    S upper_bound(U key) const { return bound(key,true); }
    S count(U key) const { return upper_bound(key)-lower_bound(key); }
    std::optional<U> predecessor(U key) const {
        const auto i=upper_bound(key);return i ? std::optional<U>{at(i-1)} : std::nullopt;
    }
    std::optional<U> successor(U key) const {
        const auto i=lower_bound(key);return i<n_ ? std::optional<U>{at(i)} : std::nullopt;
    }
    S packed_low_bits() const { return n_*width_; }
    S unary_high_bits() const { return high_ ? high_->size() : 0; }
};

} // namespace eez::daily
