#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AffineXorMap.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorMap.hpp.html
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class AffineXorMap {
    using U=std::uint64_t;
    std::vector<U> columns_;
    U offset_;

    bool fits(U x) const noexcept { return width()==64||(x>>width())==0; }
    U linear(U x) const noexcept {
        U y=0;
        for (;x;x&=x-1) y^=columns_[std::countr_zero(x)];
        return y;
    }

    struct Reduction {
        std::array<U,64> pivot{},source{};
        std::size_t rank=0;
    };

    Reduction reduce() const noexcept {
        Reduction r;
        for (std::size_t i=0;i<width();++i) {
            U x=columns_[i],witness=U{1}<<i;
            while (x) {
                const auto p=std::bit_width(x)-1;
                if (r.pivot[p]) { x^=r.pivot[p];witness^=r.source[p]; }
                else { r.pivot[p]=x;r.source[p]=witness;++r.rank;break; }
            }
        }
        return r;
    }

public:
    // columns[i] is the image of the i-th one-hot bit under the linear part.
    explicit AffineXorMap(std::vector<U> columns,U offset=0):
        columns_(std::move(columns)),offset_(offset) {
        if (width()>64||!fits(offset_)) throw std::invalid_argument("invalid XOR map width or offset");
        for (const auto x:columns_) if (!fits(x)) throw std::invalid_argument("XOR map column outside width");
    }

    static AffineXorMap identity(std::size_t width) {
        if (width>64) throw std::invalid_argument("invalid XOR map width");
        std::vector<U> images(width);
        for (std::size_t i=0;i<width;++i) images[i]=U{1}<<i;
        return AffineXorMap(std::move(images));
    }

    std::size_t width() const noexcept { return columns_.size(); }
    U offset() const noexcept { return offset_; }
    const auto& columns() const noexcept { return columns_; }

    U apply(U x) const {
        if (!fits(x)) throw std::out_of_range("XOR map argument outside width");
        return linear(x)^offset_;
    }

    // this.compose(inner).apply(x) == this->apply(inner.apply(x)).
    AffineXorMap compose(const AffineXorMap& inner) const {
        if (width()!=inner.width()) throw std::invalid_argument("XOR map widths differ");
        std::vector<U> images;
        images.reserve(width());
        for (const auto x:inner.columns_) images.push_back(linear(x));
        return AffineXorMap(std::move(images),linear(inner.offset_)^offset_);
    }

    AffineXorMap power(U k) const {
        auto result=identity(width()),base=*this;
        while (k) {
            if (k&1) result=result.compose(base);
            k>>=1;
            if (k) base=base.compose(base);
        }
        return result;
    }

    std::size_t rank() const noexcept { return reduce().rank; }

    std::optional<AffineXorMap> inverse() const {
        const auto r=reduce();
        if (r.rank!=width()) return std::nullopt;
        std::vector<U> images(width());
        for (std::size_t i=0;i<width();++i) {
            U x=U{1}<<i;
            while (x) {
                const auto p=std::bit_width(x)-1;
                x^=r.pivot[p];
                images[i]^=r.source[p];
            }
        }
        AffineXorMap inv(std::move(images));
        inv.offset_=inv.linear(offset_);
        return inv;
    }
};

} // namespace eez::daily
