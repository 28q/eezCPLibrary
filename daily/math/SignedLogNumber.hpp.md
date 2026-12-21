---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_signed_log_number.cpp
    title: tests/daily_signed_log_number.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/SignedLogNumber.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/SignedLogNumber.hpp
  bundledCode: "#line 2 \"daily/math/SignedLogNumber.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SignedLogNumber.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <compare>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Stores sign\
    \ and log(abs(value)); zero has its own exact representation.\nclass SignedLogNumber\
    \ {\n    using R=long double;\n    int sign_=0;\n    R logarithm_=0;\n\n    static\
    \ SignedLogNumber pack(int sign,R logarithm) {\n        if (!std::isfinite(logarithm))\
    \ throw std::overflow_error(\"log magnitude out of range\");\n        SignedLogNumber\
    \ out;\n        out.sign_=sign;\n        out.logarithm_=logarithm;\n        return\
    \ out;\n    }\n\npublic:\n    SignedLogNumber()=default;\n    explicit SignedLogNumber(R\
    \ value) {\n        if (!std::isfinite(value)) throw std::invalid_argument(\"\
    nonfinite signed log input\");\n        if (value!=0) {\n            sign_=value<0?-1:1;\n\
    \            logarithm_=std::log(std::abs(value));\n        }\n    }\n\n    static\
    \ SignedLogNumber from_log(int sign,R log_abs) {\n        if (sign<-1||sign>1||std::isnan(log_abs)||log_abs==std::numeric_limits<R>::infinity())\n\
    \            throw std::invalid_argument(\"invalid signed log representation\"\
    );\n        if (!sign||log_abs==-std::numeric_limits<R>::infinity()) return {};\n\
    \        return pack(sign,log_abs);\n    }\n\n    int sign() const noexcept {\
    \ return sign_; }\n    R log_abs() const noexcept { return sign_?logarithm_:-std::numeric_limits<R>::infinity();\
    \ }\n\n    R value() const {\n        if (!sign_) return 0;\n        const R magnitude=std::exp(logarithm_);\n\
    \        return sign_<0?-magnitude:magnitude;\n    }\n\n    friend bool operator==(SignedLogNumber,SignedLogNumber)=default;\n\
    \    friend std::strong_ordering operator<=>(SignedLogNumber a,SignedLogNumber\
    \ b) noexcept {\n        if (a.sign_!=b.sign_) return a.sign_<=>b.sign_;\n   \
    \     if (a.logarithm_==b.logarithm_) return std::strong_ordering::equal;\n  \
    \      const bool smaller=(a.logarithm_<b.logarithm_)==(a.sign_>0);\n        return\
    \ smaller?std::strong_ordering::less:std::strong_ordering::greater;\n    }\n\n\
    \    SignedLogNumber operator-() const noexcept {\n        auto out=*this;\n \
    \       out.sign_=-out.sign_;\n        return out;\n    }\n\n    friend SignedLogNumber\
    \ operator+(SignedLogNumber a,SignedLogNumber b) {\n        if (!a.sign_) return\
    \ b;\n        if (!b.sign_) return a;\n        if (a.logarithm_<b.logarithm_)\
    \ std::swap(a,b);\n        const R delta=b.logarithm_-a.logarithm_;\n        if\
    \ (a.sign_==b.sign_)\n            return pack(a.sign_,a.logarithm_+std::log1p(std::exp(delta)));\n\
    \        if (delta==0) return {};\n        return pack(a.sign_,a.logarithm_+std::log(-std::expm1(delta)));\n\
    \    }\n    friend SignedLogNumber operator-(SignedLogNumber a,SignedLogNumber\
    \ b) { return a+(-b); }\n\n    friend SignedLogNumber operator*(SignedLogNumber\
    \ a,SignedLogNumber b) {\n        if (!a.sign_||!b.sign_) return {};\n       \
    \ return pack(a.sign_*b.sign_,a.logarithm_+b.logarithm_);\n    }\n    friend SignedLogNumber\
    \ operator/(SignedLogNumber a,SignedLogNumber b) {\n        if (!b.sign_) throw\
    \ std::domain_error(\"signed log division by zero\");\n        if (!a.sign_) return\
    \ {};\n        return pack(a.sign_*b.sign_,a.logarithm_-b.logarithm_);\n    }\n\
    \n    SignedLogNumber& operator+=(SignedLogNumber b) { return *this=*this+b; }\n\
    \    SignedLogNumber& operator-=(SignedLogNumber b) { return *this=*this-b; }\n\
    \    SignedLogNumber& operator*=(SignedLogNumber b) { return *this=*this*b; }\n\
    \    SignedLogNumber& operator/=(SignedLogNumber b) { return *this=*this/b; }\n\
    \n    SignedLogNumber power(std::int64_t exponent) const {\n        if (!exponent)\
    \ return pack(1,0);\n        if (!sign_) {\n            if (exponent<0) throw\
    \ std::domain_error(\"negative power of zero\");\n            return {};\n   \
    \     }\n        return pack(exponent%2?sign_:1,logarithm_*static_cast<R>(exponent));\n\
    \    }\n};\n\ninline std::vector<long double> normalize_log_weights(std::span<const\
    \ SignedLogNumber> weights) {\n    using R=long double;\n    R peak=-std::numeric_limits<R>::infinity();\n\
    \    for (const auto weight:weights) {\n        if (weight.sign()<0) throw std::invalid_argument(\"\
    negative log weight\");\n        if (weight.sign()) peak=std::max(peak,weight.log_abs());\n\
    \    }\n    if (!std::isfinite(peak)) throw std::domain_error(\"zero total log\
    \ weight\");\n    std::vector<R> result(weights.size());\n    R total=0,carry=0;\n\
    \    for (std::size_t i=0;i<weights.size();++i) {\n        if (weights[i].sign())\
    \ result[i]=std::exp(weights[i].log_abs()-peak);\n        const R term=result[i]-carry,next=total+term;\n\
    \        carry=(next-total)-term;\n        total=next;\n    }\n    for (auto&\
    \ x:result) x/=total;\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SignedLogNumber.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/SignedLogNumber.hpp.html\n#include\
    \ <algorithm>\n#include <cmath>\n#include <compare>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Stores sign and\
    \ log(abs(value)); zero has its own exact representation.\nclass SignedLogNumber\
    \ {\n    using R=long double;\n    int sign_=0;\n    R logarithm_=0;\n\n    static\
    \ SignedLogNumber pack(int sign,R logarithm) {\n        if (!std::isfinite(logarithm))\
    \ throw std::overflow_error(\"log magnitude out of range\");\n        SignedLogNumber\
    \ out;\n        out.sign_=sign;\n        out.logarithm_=logarithm;\n        return\
    \ out;\n    }\n\npublic:\n    SignedLogNumber()=default;\n    explicit SignedLogNumber(R\
    \ value) {\n        if (!std::isfinite(value)) throw std::invalid_argument(\"\
    nonfinite signed log input\");\n        if (value!=0) {\n            sign_=value<0?-1:1;\n\
    \            logarithm_=std::log(std::abs(value));\n        }\n    }\n\n    static\
    \ SignedLogNumber from_log(int sign,R log_abs) {\n        if (sign<-1||sign>1||std::isnan(log_abs)||log_abs==std::numeric_limits<R>::infinity())\n\
    \            throw std::invalid_argument(\"invalid signed log representation\"\
    );\n        if (!sign||log_abs==-std::numeric_limits<R>::infinity()) return {};\n\
    \        return pack(sign,log_abs);\n    }\n\n    int sign() const noexcept {\
    \ return sign_; }\n    R log_abs() const noexcept { return sign_?logarithm_:-std::numeric_limits<R>::infinity();\
    \ }\n\n    R value() const {\n        if (!sign_) return 0;\n        const R magnitude=std::exp(logarithm_);\n\
    \        return sign_<0?-magnitude:magnitude;\n    }\n\n    friend bool operator==(SignedLogNumber,SignedLogNumber)=default;\n\
    \    friend std::strong_ordering operator<=>(SignedLogNumber a,SignedLogNumber\
    \ b) noexcept {\n        if (a.sign_!=b.sign_) return a.sign_<=>b.sign_;\n   \
    \     if (a.logarithm_==b.logarithm_) return std::strong_ordering::equal;\n  \
    \      const bool smaller=(a.logarithm_<b.logarithm_)==(a.sign_>0);\n        return\
    \ smaller?std::strong_ordering::less:std::strong_ordering::greater;\n    }\n\n\
    \    SignedLogNumber operator-() const noexcept {\n        auto out=*this;\n \
    \       out.sign_=-out.sign_;\n        return out;\n    }\n\n    friend SignedLogNumber\
    \ operator+(SignedLogNumber a,SignedLogNumber b) {\n        if (!a.sign_) return\
    \ b;\n        if (!b.sign_) return a;\n        if (a.logarithm_<b.logarithm_)\
    \ std::swap(a,b);\n        const R delta=b.logarithm_-a.logarithm_;\n        if\
    \ (a.sign_==b.sign_)\n            return pack(a.sign_,a.logarithm_+std::log1p(std::exp(delta)));\n\
    \        if (delta==0) return {};\n        return pack(a.sign_,a.logarithm_+std::log(-std::expm1(delta)));\n\
    \    }\n    friend SignedLogNumber operator-(SignedLogNumber a,SignedLogNumber\
    \ b) { return a+(-b); }\n\n    friend SignedLogNumber operator*(SignedLogNumber\
    \ a,SignedLogNumber b) {\n        if (!a.sign_||!b.sign_) return {};\n       \
    \ return pack(a.sign_*b.sign_,a.logarithm_+b.logarithm_);\n    }\n    friend SignedLogNumber\
    \ operator/(SignedLogNumber a,SignedLogNumber b) {\n        if (!b.sign_) throw\
    \ std::domain_error(\"signed log division by zero\");\n        if (!a.sign_) return\
    \ {};\n        return pack(a.sign_*b.sign_,a.logarithm_-b.logarithm_);\n    }\n\
    \n    SignedLogNumber& operator+=(SignedLogNumber b) { return *this=*this+b; }\n\
    \    SignedLogNumber& operator-=(SignedLogNumber b) { return *this=*this-b; }\n\
    \    SignedLogNumber& operator*=(SignedLogNumber b) { return *this=*this*b; }\n\
    \    SignedLogNumber& operator/=(SignedLogNumber b) { return *this=*this/b; }\n\
    \n    SignedLogNumber power(std::int64_t exponent) const {\n        if (!exponent)\
    \ return pack(1,0);\n        if (!sign_) {\n            if (exponent<0) throw\
    \ std::domain_error(\"negative power of zero\");\n            return {};\n   \
    \     }\n        return pack(exponent%2?sign_:1,logarithm_*static_cast<R>(exponent));\n\
    \    }\n};\n\ninline std::vector<long double> normalize_log_weights(std::span<const\
    \ SignedLogNumber> weights) {\n    using R=long double;\n    R peak=-std::numeric_limits<R>::infinity();\n\
    \    for (const auto weight:weights) {\n        if (weight.sign()<0) throw std::invalid_argument(\"\
    negative log weight\");\n        if (weight.sign()) peak=std::max(peak,weight.log_abs());\n\
    \    }\n    if (!std::isfinite(peak)) throw std::domain_error(\"zero total log\
    \ weight\");\n    std::vector<R> result(weights.size());\n    R total=0,carry=0;\n\
    \    for (std::size_t i=0;i<weights.size();++i) {\n        if (weights[i].sign())\
    \ result[i]=std::exp(weights[i].log_abs()-peak);\n        const R term=result[i]-carry,next=total+term;\n\
    \        carry=(next-total)-term;\n        total=next;\n    }\n    for (auto&\
    \ x:result) x/=total;\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/SignedLogNumber.hpp
  requiredBy:
  - tests/daily_signed_log_number.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/SignedLogNumber.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D\u5BFE\u6570\u30B9\u30B1\u30FC\u30EB\u306E\u6570"
---

## 問題

桁の大きく異なる重みや極小確率に対して、通常の浮動小数点値へ戻さず四則演算を行う。
符号の異なる重みの和も扱い、非負重み列から確率分布を得る。

## API

- `SignedLogNumber(value)`: 有限の long double から構築する。デフォルトはゼロ。
  `from_log(sign, log_abs)` では符号 −1・0・1 と絶対値の自然対数を渡す。
  符号 0 または対数 −∞ はゼロとして扱う。NaN、対数 +∞、不正な符号は std::invalid_argument。
- `sign()` / `log_abs()` / `value()`: 符号、絶対値の対数、通常の長倍精度値への変換。
  ゼロの対数は −∞。value() に変換したときだけ、普通の桁範囲によりゼロや無限大になりうる。
- 四則演算、符号反転、大小比較、`power(int64_t)` に対応する。
  ゼロ除算・ゼロの負のべきは std::domain_error。対数自体が表現範囲を超える演算は std::overflow_error。
- `normalize_log_weights(weights)`: 非負の重みを普通の確率値の列に変換する。
  負の重みは std::invalid_argument、空列・全ゼロは std::domain_error。

加減算は log1p・expm1 を使い、桁差や相殺で精度を失いにくくする。
厳密演算ではなく、対数が同じ値に丸められた異符号の二項は区別できない。

## 計算量

各値の演算は時間・空間ともに \\(O(1)\\)。
確率値への正規化は \\(O(N)\\) 時間・空間。
非負重みの最大対数を全項から引くため、巨大な普通の値や普通の総和を計算しない。

## 使用例

~~~cpp
#include "daily/math/SignedLogNumber.hpp"
#include <cassert>
#include <cmath>
int main() {
    using eez::daily::SignedLogNumber;
    const auto a=SignedLogNumber::from_log(1,-20000);
    const auto b=SignedLogNumber::from_log(1,-20000-std::log(2.L));
    const auto result=a-b;
    assert(result.sign()==1);
    assert(std::abs((result/a).value()-0.5L)<1e-12L);
}
~~~
