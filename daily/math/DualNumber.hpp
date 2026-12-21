#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/DualNumber.hpp
// https://28q.github.io/eezCPLibrary/daily/math/DualNumber.hpp.html
#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>

namespace eez::daily {

// First-order forward automatic differentiation with N independent tangent directions.
template<class T,std::size_t N=1>
class DualNumber {
public:
    using Gradient=std::array<T,N>;

private:
    T value_{};
    Gradient tangent_{};

    static DualNumber chain(const DualNumber& a,T value,const T& derivative) {
        Gradient out{};
        for (std::size_t i=0;i<N;++i) out[i]=derivative*a.tangent_[i];
        return {std::move(value),std::move(out)};
    }

public:
    DualNumber()=default;
    DualNumber(T value,Gradient tangent={}):value_(std::move(value)),tangent_(std::move(tangent)) {}

    static DualNumber variable(T value,std::size_t direction=0) {
        if (direction>=N) throw std::out_of_range("dual-number direction");
        Gradient out{};
        out[direction]=T{1};
        return {std::move(value),std::move(out)};
    }

    const T& value() const noexcept { return value_; }
    const Gradient& gradient() const noexcept { return tangent_; }

    DualNumber operator-() const {
        Gradient out{};
        for (std::size_t i=0;i<N;++i) out[i]=T{}-tangent_[i];
        return {T{}-value_,std::move(out)};
    }

    friend DualNumber operator+(const DualNumber& a,const DualNumber& b) {
        Gradient out{};
        for (std::size_t i=0;i<N;++i) out[i]=a.tangent_[i]+b.tangent_[i];
        return {a.value_+b.value_,std::move(out)};
    }
    friend DualNumber operator-(const DualNumber& a,const DualNumber& b) {
        Gradient out{};
        for (std::size_t i=0;i<N;++i) out[i]=a.tangent_[i]-b.tangent_[i];
        return {a.value_-b.value_,std::move(out)};
    }
    friend DualNumber operator*(const DualNumber& a,const DualNumber& b) {
        Gradient out{};
        for (std::size_t i=0;i<N;++i)
            out[i]=a.tangent_[i]*b.value_+a.value_*b.tangent_[i];
        return {a.value_*b.value_,std::move(out)};
    }
    friend DualNumber operator/(const DualNumber& a,const DualNumber& b) {
        const T quotient=a.value_/b.value_;
        Gradient out{};
        for (std::size_t i=0;i<N;++i) out[i]=(a.tangent_[i]-quotient*b.tangent_[i])/b.value_;
        return {quotient,std::move(out)};
    }

    DualNumber& operator+=(const DualNumber& b) { return *this=*this+b; }
    DualNumber& operator-=(const DualNumber& b) { return *this=*this-b; }
    DualNumber& operator*=(const DualNumber& b) { return *this=*this*b; }
    DualNumber& operator/=(const DualNumber& b) { return *this=*this/b; }

    template<std::unsigned_integral U> requires (sizeof(U)<=sizeof(std::uint64_t))
    friend DualNumber integer_power(DualNumber a,U exponent) {
        std::uint64_t n=exponent;
        DualNumber out(T{1});
        for (;n;n>>=1) {
            if (n&1) out*=a;
            if (n>1) a*=a;
        }
        return out;
    }
    friend DualNumber integer_power(DualNumber a,std::int64_t exponent) {
        using U=std::uint64_t;
        U n=static_cast<U>(exponent);
        if (exponent<0) { a=DualNumber(T{1})/a;n=U{0}-n; }
        return integer_power(std::move(a),n);
    }

    friend DualNumber sin(const DualNumber& a) requires std::floating_point<T> {
        return chain(a,std::sin(a.value_),std::cos(a.value_));
    }
    friend DualNumber cos(const DualNumber& a) requires std::floating_point<T> {
        return chain(a,std::cos(a.value_),-std::sin(a.value_));
    }
    friend DualNumber tan(const DualNumber& a) requires std::floating_point<T> {
        const T v=std::tan(a.value_);
        return chain(a,v,T{1}+v*v);
    }
    friend DualNumber exp(const DualNumber& a) requires std::floating_point<T> {
        const T v=std::exp(a.value_);
        return chain(a,v,v);
    }
    friend DualNumber expm1(const DualNumber& a) requires std::floating_point<T> {
        return chain(a,std::expm1(a.value_),std::exp(a.value_));
    }
    friend DualNumber log(const DualNumber& a) requires std::floating_point<T> {
        return chain(a,std::log(a.value_),T{1}/a.value_);
    }
    friend DualNumber log1p(const DualNumber& a) requires std::floating_point<T> {
        return chain(a,std::log1p(a.value_),T{1}/(T{1}+a.value_));
    }
    friend DualNumber sqrt(const DualNumber& a) requires std::floating_point<T> {
        const T v=std::sqrt(a.value_);
        return chain(a,v,T{0.5}/v);
    }
};

} // namespace eez::daily
