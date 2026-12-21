#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/Montgomery64.hpp
// https://28q.github.io/eezCPLibrary/daily/math/Montgomery64.hpp.html
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace eez::daily {

class Montgomery64 {
    using U=std::uint64_t;
    struct Wide { U hi,lo; };
    U m_,neg_inverse_=1,radix2_=0,one_=0;

    static constexpr Wide wide_product(U x,U y) noexcept {
        const U x0=static_cast<std::uint32_t>(x),y0=static_cast<std::uint32_t>(y);
        const U z=x0*y0,t=(x>>32)*y0+(z>>32);
        const U s=x0*(y>>32)+static_cast<std::uint32_t>(t);
        return {(x>>32)*(y>>32)+(t>>32)+(s>>32),(s<<32)|static_cast<std::uint32_t>(z)};
    }

    constexpr U reduce(Wide x) const noexcept {
        const auto offset=wide_product(x.lo*neg_inverse_,m_);
        const bool carry=x.lo+offset.lo<x.lo;
        const U hi=x.hi+offset.hi;
        const U raw=hi+carry;
        // The quotient of (x + offset) by 2^64 can be 65 bits for large m.
        const bool overflow=hi<x.hi||raw<hi;
        return overflow||raw>=m_?raw-m_:raw;
    }

    constexpr U add_raw(U a,U b) const noexcept { return a>=m_-b?a-(m_-b):a+b; }

public:
    class Residue {
        U data_=0;
        explicit constexpr Residue(U x):data_(x) {}
        friend class Montgomery64;
    public:
        constexpr Residue()=default;
        friend constexpr bool operator==(Residue,Residue)=default;
    };

    explicit constexpr Montgomery64(U modulus):m_(modulus) {
        if (!(m_&1)) throw std::invalid_argument("Montgomery modulus must be positive and odd");
        U inverse=1;
        for (unsigned i=0;i<6;++i) inverse*=2-m_*inverse;
        neg_inverse_=U{0}-inverse;
        one_=(U{0}-m_)%m_;
        radix2_=one_;
        for (unsigned i=0;i<64;++i) radix2_=add_raw(radix2_,radix2_);
    }

    constexpr U modulus() const noexcept { return m_; }
    constexpr Residue one() const noexcept { return Residue(one_); }

    // Only combine residues made for the same modulus.
    constexpr Residue encode(U x) const noexcept { return Residue(reduce(wide_product(x%m_,radix2_))); }
    constexpr Residue encode_signed(std::int64_t x) const noexcept {
        const auto u=static_cast<U>(x);
        if (x>=0) return encode(u);
        const auto v=(U{0}-u)%m_;
        return encode(v?m_-v:0);
    }
    constexpr U decode(Residue x) const noexcept { return reduce({0,x.data_}); }

    constexpr Residue add(Residue a,Residue b) const noexcept {
        return Residue(add_raw(a.data_,b.data_));
    }
    constexpr Residue subtract(Residue a,Residue b) const noexcept {
        return Residue(a.data_>=b.data_?a.data_-b.data_:m_-(b.data_-a.data_));
    }
    constexpr Residue multiply(Residue a,Residue b) const noexcept {
        return Residue(reduce(wide_product(a.data_,b.data_)));
    }

    constexpr Residue power(Residue a,U exponent) const noexcept {
        auto r=one();
        for (;exponent;exponent>>=1,a=multiply(a,a))
            if (exponent&1) r=multiply(r,a);
        return r;
    }

    constexpr std::optional<Residue> inverse(Residue a) const noexcept {
        U x=m_,y=decode(a);
        Residue p{},q=one();
        while (y) {
            const auto quotient=x/y,rem=x%y;
            const auto next=subtract(p,multiply(encode(quotient),q));
            x=y;y=rem;p=q;q=next;
        }
        if (x!=1) return std::nullopt;
        return p;
    }
};

} // namespace eez::daily
