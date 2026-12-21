#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SignedLogNumber.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SignedLogNumber.hpp.html
#include <algorithm>
#include <cmath>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Stores sign and log(abs(value)); zero has its own exact representation.
class SignedLogNumber {
    using R=long double;
    int sign_=0;
    R logarithm_=0;

    static SignedLogNumber pack(int sign,R logarithm) {
        if (!std::isfinite(logarithm)) throw std::overflow_error("log magnitude out of range");
        SignedLogNumber out;
        out.sign_=sign;
        out.logarithm_=logarithm;
        return out;
    }

public:
    SignedLogNumber()=default;
    explicit SignedLogNumber(R value) {
        if (!std::isfinite(value)) throw std::invalid_argument("nonfinite signed log input");
        if (value!=0) {
            sign_=value<0?-1:1;
            logarithm_=std::log(std::abs(value));
        }
    }

    static SignedLogNumber from_log(int sign,R log_abs) {
        if (sign<-1||sign>1||std::isnan(log_abs)||log_abs==std::numeric_limits<R>::infinity())
            throw std::invalid_argument("invalid signed log representation");
        if (!sign||log_abs==-std::numeric_limits<R>::infinity()) return {};
        return pack(sign,log_abs);
    }

    int sign() const noexcept { return sign_; }
    R log_abs() const noexcept { return sign_?logarithm_:-std::numeric_limits<R>::infinity(); }

    R value() const {
        if (!sign_) return 0;
        const R magnitude=std::exp(logarithm_);
        return sign_<0?-magnitude:magnitude;
    }

    friend bool operator==(SignedLogNumber,SignedLogNumber)=default;
    friend std::strong_ordering operator<=>(SignedLogNumber a,SignedLogNumber b) noexcept {
        if (a.sign_!=b.sign_) return a.sign_<=>b.sign_;
        if (a.logarithm_==b.logarithm_) return std::strong_ordering::equal;
        const bool smaller=(a.logarithm_<b.logarithm_)==(a.sign_>0);
        return smaller?std::strong_ordering::less:std::strong_ordering::greater;
    }

    SignedLogNumber operator-() const noexcept {
        auto out=*this;
        out.sign_=-out.sign_;
        return out;
    }

    friend SignedLogNumber operator+(SignedLogNumber a,SignedLogNumber b) {
        if (!a.sign_) return b;
        if (!b.sign_) return a;
        if (a.logarithm_<b.logarithm_) std::swap(a,b);
        const R delta=b.logarithm_-a.logarithm_;
        if (a.sign_==b.sign_)
            return pack(a.sign_,a.logarithm_+std::log1p(std::exp(delta)));
        if (delta==0) return {};
        return pack(a.sign_,a.logarithm_+std::log(-std::expm1(delta)));
    }
    friend SignedLogNumber operator-(SignedLogNumber a,SignedLogNumber b) { return a+(-b); }

    friend SignedLogNumber operator*(SignedLogNumber a,SignedLogNumber b) {
        if (!a.sign_||!b.sign_) return {};
        return pack(a.sign_*b.sign_,a.logarithm_+b.logarithm_);
    }
    friend SignedLogNumber operator/(SignedLogNumber a,SignedLogNumber b) {
        if (!b.sign_) throw std::domain_error("signed log division by zero");
        if (!a.sign_) return {};
        return pack(a.sign_*b.sign_,a.logarithm_-b.logarithm_);
    }

    SignedLogNumber& operator+=(SignedLogNumber b) { return *this=*this+b; }
    SignedLogNumber& operator-=(SignedLogNumber b) { return *this=*this-b; }
    SignedLogNumber& operator*=(SignedLogNumber b) { return *this=*this*b; }
    SignedLogNumber& operator/=(SignedLogNumber b) { return *this=*this/b; }

    SignedLogNumber power(std::int64_t exponent) const {
        if (!exponent) return pack(1,0);
        if (!sign_) {
            if (exponent<0) throw std::domain_error("negative power of zero");
            return {};
        }
        return pack(exponent%2?sign_:1,logarithm_*static_cast<R>(exponent));
    }
};

inline std::vector<long double> normalize_log_weights(std::span<const SignedLogNumber> weights) {
    using R=long double;
    R peak=-std::numeric_limits<R>::infinity();
    for (const auto weight:weights) {
        if (weight.sign()<0) throw std::invalid_argument("negative log weight");
        if (weight.sign()) peak=std::max(peak,weight.log_abs());
    }
    if (!std::isfinite(peak)) throw std::domain_error("zero total log weight");
    std::vector<R> result(weights.size());
    R total=0,carry=0;
    for (std::size_t i=0;i<weights.size();++i) {
        if (weights[i].sign()) result[i]=std::exp(weights[i].log_abs()-peak);
        const R term=result[i]-carry,next=total+term;
        carry=(next-total)-term;
        total=next;
    }
    for (auto& x:result) x/=total;
    return result;
}

} // namespace eez::daily
