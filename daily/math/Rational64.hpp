#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/Rational64.hpp
// https://28q.github.io/eezCPLibrary/daily/math/Rational64.hpp.html
#include <compare>
#include <concepts>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace eez::daily {

class Rational64 {
    using I=std::int64_t;
    using U=std::uint64_t;
    struct Wide { U hi,lo; friend auto operator<=>(Wide,Wide)=default; };
    static constexpr U sign=U{1}<<63;
    I n_=0;
    U d_=1;

    template<std::integral T>
    static constexpr bool neg(T x) {
        if constexpr (std::signed_integral<T>) return x<0;
        return false;
    }
    template<std::integral T>
    static constexpr U magnitude(T x) {
        static_assert(sizeof(T)<=sizeof(U));
        const auto u=static_cast<U>(x);
        return neg(x)?U{0}-u:u;
    }

    static constexpr Wide mult(U x,U y) {
        const U lo_x=static_cast<std::uint32_t>(x),lo_y=static_cast<std::uint32_t>(y);
        const U a=lo_x*lo_y,b=(x>>32)*lo_y+(a>>32);
        const U c=static_cast<std::uint32_t>(b)+lo_x*(y>>32);
        return {(x>>32)*(y>>32)+(b>>32)+(c>>32),(c<<32)|static_cast<std::uint32_t>(a)};
    }
    static constexpr Wide add(Wide x,Wide y) {
        const U lo=x.lo+y.lo;
        return {x.hi+y.hi+(lo<x.lo),lo};
    }
    static constexpr Wide sub(Wide x,Wide y) {
        return {x.hi-y.hi-(x.lo<y.lo),x.lo-y.lo};
    }
    static constexpr std::pair<Wide,U> divmod(Wide x,U d) {
        if (d==1) return {x,0};
        if (!x.hi) return {{0,x.lo/d},x.lo%d};
        Wide q{};
        U rem=0;
        for (unsigned bit=128;bit-->0;) {
            const auto edge=bit>=64?(x.hi>>(bit-64))&1:(x.lo>>bit)&1;
            const bool carry=rem>=sign;
            rem=(rem<<1)|edge;
            if (carry||rem>=d) {
                rem-=d;
                if (bit>=64) q.hi|=U{1}<<(bit-64);
                else q.lo|=U{1}<<bit;
            }
        }
        return {q,rem};
    }

    static constexpr Rational64 pack(Wide n,Wide d,bool negative) {
        if (!n.hi&&!n.lo) return {};
        if (n.hi||d.hi||n.lo>sign||(!negative&&n.lo==sign))
            throw std::overflow_error("reduced rational out of range");
        Rational64 out;
        out.n_=negative?(n.lo==sign?std::numeric_limits<I>::min():-static_cast<I>(n.lo)):
                        static_cast<I>(n.lo);
        out.d_=d.lo;
        return out;
    }

    static constexpr Rational64 plus_minus(Rational64 a,Rational64 b,bool subtract) {
        const U g=std::gcd(a.d_,b.d_);
        const auto p=mult(magnitude(a.n_),b.d_/g),q=mult(magnitude(b.n_),a.d_/g);
        const bool neg_a=neg(a.n_),neg_b=neg(b.n_)!=subtract;
        const bool negative=neg_a==neg_b||p>=q?neg_a:neg_b;
        const Wide n=neg_a==neg_b?add(p,q):p>=q?sub(p,q):sub(q,p);
        if (!n.hi&&!n.lo) return {};
        // Any remaining common factor must divide gcd(a.denominator,b.denominator).
        const U common=std::gcd(divmod(n,g).second,g);
        return pack(divmod(n,common).first,mult(a.d_/g,b.d_/common),negative);
    }

public:
    constexpr Rational64()=default;

    template<std::integral A,std::integral B=U>
    constexpr Rational64(A numerator,B denominator=B{1}) {
        const U n=magnitude(numerator),d=magnitude(denominator);
        if (!d) throw std::invalid_argument("zero rational denominator");
        const U g=std::gcd(n,d);
        *this=pack({0,n/g},{0,d/g},neg(numerator)!=neg(denominator));
    }

    constexpr I numerator() const noexcept { return n_; }
    constexpr U denominator() const noexcept { return d_; }
    friend constexpr bool operator==(Rational64,Rational64)=default;
    friend constexpr std::strong_ordering operator<=>(Rational64 a,Rational64 b) {
        if (neg(a.n_)!=neg(b.n_)) return a.n_<=>b.n_;
        const auto p=mult(magnitude(a.n_),b.d_),q=mult(magnitude(b.n_),a.d_);
        return neg(a.n_)?q<=>p:p<=>q;
    }

    constexpr Rational64 operator-() const { return pack({0,magnitude(n_)},{0,d_},!neg(n_)); }
    friend constexpr Rational64 operator+(Rational64 a,Rational64 b) { return plus_minus(a,b,false); }
    friend constexpr Rational64 operator-(Rational64 a,Rational64 b) { return plus_minus(a,b,true); }

    friend constexpr Rational64 operator*(Rational64 a,Rational64 b) {
        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,b.d_),h=std::gcd(y,a.d_);
        return pack(mult(x/g,y/h),mult(a.d_/h,b.d_/g),neg(a.n_)!=neg(b.n_));
    }
    friend constexpr Rational64 operator/(Rational64 a,Rational64 b) {
        if (!b.n_) throw std::domain_error("rational division by zero");
        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,y),h=std::gcd(a.d_,b.d_);
        return pack(mult(x/g,b.d_/h),mult(a.d_/h,y/g),neg(a.n_)!=neg(b.n_));
    }
    constexpr Rational64& operator+=(Rational64 other) { return *this=*this+other; }
    constexpr Rational64& operator-=(Rational64 other) { return *this=*this-other; }
    constexpr Rational64& operator*=(Rational64 other) { return *this=*this*other; }
    constexpr Rational64& operator/=(Rational64 other) { return *this=*this/other; }
};

} // namespace eez::daily
