---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dual_number.cpp
    title: tests/daily_dual_number.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/DualNumber.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/DualNumber.hpp
  bundledCode: "#line 2 \"daily/math/DualNumber.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/DualNumber.hpp.html\n\
    #include <array>\n#include <cmath>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\n// First-order forward automatic differentiation with N independent tangent\
    \ directions.\ntemplate<class T,std::size_t N=1>\nclass DualNumber {\npublic:\n\
    \    using Gradient=std::array<T,N>;\n\nprivate:\n    T value_{};\n    Gradient\
    \ tangent_{};\n\n    static DualNumber chain(const DualNumber& a,T value,const\
    \ T& derivative) {\n        Gradient out{};\n        for (std::size_t i=0;i<N;++i)\
    \ out[i]=derivative*a.tangent_[i];\n        return {std::move(value),std::move(out)};\n\
    \    }\n\npublic:\n    DualNumber()=default;\n    DualNumber(T value,Gradient\
    \ tangent={}):value_(std::move(value)),tangent_(std::move(tangent)) {}\n\n   \
    \ static DualNumber variable(T value,std::size_t direction=0) {\n        if (direction>=N)\
    \ throw std::out_of_range(\"dual-number direction\");\n        Gradient out{};\n\
    \        out[direction]=T{1};\n        return {std::move(value),std::move(out)};\n\
    \    }\n\n    const T& value() const noexcept { return value_; }\n    const Gradient&\
    \ gradient() const noexcept { return tangent_; }\n\n    DualNumber operator-()\
    \ const {\n        Gradient out{};\n        for (std::size_t i=0;i<N;++i) out[i]=T{}-tangent_[i];\n\
    \        return {T{}-value_,std::move(out)};\n    }\n\n    friend DualNumber operator+(const\
    \ DualNumber& a,const DualNumber& b) {\n        Gradient out{};\n        for (std::size_t\
    \ i=0;i<N;++i) out[i]=a.tangent_[i]+b.tangent_[i];\n        return {a.value_+b.value_,std::move(out)};\n\
    \    }\n    friend DualNumber operator-(const DualNumber& a,const DualNumber&\
    \ b) {\n        Gradient out{};\n        for (std::size_t i=0;i<N;++i) out[i]=a.tangent_[i]-b.tangent_[i];\n\
    \        return {a.value_-b.value_,std::move(out)};\n    }\n    friend DualNumber\
    \ operator*(const DualNumber& a,const DualNumber& b) {\n        Gradient out{};\n\
    \        for (std::size_t i=0;i<N;++i)\n            out[i]=a.tangent_[i]*b.value_+a.value_*b.tangent_[i];\n\
    \        return {a.value_*b.value_,std::move(out)};\n    }\n    friend DualNumber\
    \ operator/(const DualNumber& a,const DualNumber& b) {\n        const T quotient=a.value_/b.value_;\n\
    \        Gradient out{};\n        for (std::size_t i=0;i<N;++i) out[i]=(a.tangent_[i]-quotient*b.tangent_[i])/b.value_;\n\
    \        return {quotient,std::move(out)};\n    }\n\n    DualNumber& operator+=(const\
    \ DualNumber& b) { return *this=*this+b; }\n    DualNumber& operator-=(const DualNumber&\
    \ b) { return *this=*this-b; }\n    DualNumber& operator*=(const DualNumber& b)\
    \ { return *this=*this*b; }\n    DualNumber& operator/=(const DualNumber& b) {\
    \ return *this=*this/b; }\n\n    template<std::unsigned_integral U> requires (sizeof(U)<=sizeof(std::uint64_t))\n\
    \    friend DualNumber integer_power(DualNumber a,U exponent) {\n        std::uint64_t\
    \ n=exponent;\n        DualNumber out(T{1});\n        for (;n;n>>=1) {\n     \
    \       if (n&1) out*=a;\n            if (n>1) a*=a;\n        }\n        return\
    \ out;\n    }\n    friend DualNumber integer_power(DualNumber a,std::int64_t exponent)\
    \ {\n        using U=std::uint64_t;\n        U n=static_cast<U>(exponent);\n \
    \       if (exponent<0) { a=DualNumber(T{1})/a;n=U{0}-n; }\n        return integer_power(std::move(a),n);\n\
    \    }\n\n    friend DualNumber sin(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::sin(a.value_),std::cos(a.value_));\n    }\n \
    \   friend DualNumber cos(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::cos(a.value_),-std::sin(a.value_));\n    }\n\
    \    friend DualNumber tan(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        const T v=std::tan(a.value_);\n        return chain(a,v,T{1}+v*v);\n\
    \    }\n    friend DualNumber exp(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        const T v=std::exp(a.value_);\n        return chain(a,v,v);\n   \
    \ }\n    friend DualNumber expm1(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::expm1(a.value_),std::exp(a.value_));\n    }\n\
    \    friend DualNumber log(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::log(a.value_),T{1}/a.value_);\n    }\n    friend\
    \ DualNumber log1p(const DualNumber& a) requires std::floating_point<T> {\n  \
    \      return chain(a,std::log1p(a.value_),T{1}/(T{1}+a.value_));\n    }\n   \
    \ friend DualNumber sqrt(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        const T v=std::sqrt(a.value_);\n        return chain(a,v,T{0.5}/v);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/DualNumber.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/DualNumber.hpp.html\n#include\
    \ <array>\n#include <cmath>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\n// First-order forward automatic differentiation with N independent tangent\
    \ directions.\ntemplate<class T,std::size_t N=1>\nclass DualNumber {\npublic:\n\
    \    using Gradient=std::array<T,N>;\n\nprivate:\n    T value_{};\n    Gradient\
    \ tangent_{};\n\n    static DualNumber chain(const DualNumber& a,T value,const\
    \ T& derivative) {\n        Gradient out{};\n        for (std::size_t i=0;i<N;++i)\
    \ out[i]=derivative*a.tangent_[i];\n        return {std::move(value),std::move(out)};\n\
    \    }\n\npublic:\n    DualNumber()=default;\n    DualNumber(T value,Gradient\
    \ tangent={}):value_(std::move(value)),tangent_(std::move(tangent)) {}\n\n   \
    \ static DualNumber variable(T value,std::size_t direction=0) {\n        if (direction>=N)\
    \ throw std::out_of_range(\"dual-number direction\");\n        Gradient out{};\n\
    \        out[direction]=T{1};\n        return {std::move(value),std::move(out)};\n\
    \    }\n\n    const T& value() const noexcept { return value_; }\n    const Gradient&\
    \ gradient() const noexcept { return tangent_; }\n\n    DualNumber operator-()\
    \ const {\n        Gradient out{};\n        for (std::size_t i=0;i<N;++i) out[i]=T{}-tangent_[i];\n\
    \        return {T{}-value_,std::move(out)};\n    }\n\n    friend DualNumber operator+(const\
    \ DualNumber& a,const DualNumber& b) {\n        Gradient out{};\n        for (std::size_t\
    \ i=0;i<N;++i) out[i]=a.tangent_[i]+b.tangent_[i];\n        return {a.value_+b.value_,std::move(out)};\n\
    \    }\n    friend DualNumber operator-(const DualNumber& a,const DualNumber&\
    \ b) {\n        Gradient out{};\n        for (std::size_t i=0;i<N;++i) out[i]=a.tangent_[i]-b.tangent_[i];\n\
    \        return {a.value_-b.value_,std::move(out)};\n    }\n    friend DualNumber\
    \ operator*(const DualNumber& a,const DualNumber& b) {\n        Gradient out{};\n\
    \        for (std::size_t i=0;i<N;++i)\n            out[i]=a.tangent_[i]*b.value_+a.value_*b.tangent_[i];\n\
    \        return {a.value_*b.value_,std::move(out)};\n    }\n    friend DualNumber\
    \ operator/(const DualNumber& a,const DualNumber& b) {\n        const T quotient=a.value_/b.value_;\n\
    \        Gradient out{};\n        for (std::size_t i=0;i<N;++i) out[i]=(a.tangent_[i]-quotient*b.tangent_[i])/b.value_;\n\
    \        return {quotient,std::move(out)};\n    }\n\n    DualNumber& operator+=(const\
    \ DualNumber& b) { return *this=*this+b; }\n    DualNumber& operator-=(const DualNumber&\
    \ b) { return *this=*this-b; }\n    DualNumber& operator*=(const DualNumber& b)\
    \ { return *this=*this*b; }\n    DualNumber& operator/=(const DualNumber& b) {\
    \ return *this=*this/b; }\n\n    template<std::unsigned_integral U> requires (sizeof(U)<=sizeof(std::uint64_t))\n\
    \    friend DualNumber integer_power(DualNumber a,U exponent) {\n        std::uint64_t\
    \ n=exponent;\n        DualNumber out(T{1});\n        for (;n;n>>=1) {\n     \
    \       if (n&1) out*=a;\n            if (n>1) a*=a;\n        }\n        return\
    \ out;\n    }\n    friend DualNumber integer_power(DualNumber a,std::int64_t exponent)\
    \ {\n        using U=std::uint64_t;\n        U n=static_cast<U>(exponent);\n \
    \       if (exponent<0) { a=DualNumber(T{1})/a;n=U{0}-n; }\n        return integer_power(std::move(a),n);\n\
    \    }\n\n    friend DualNumber sin(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::sin(a.value_),std::cos(a.value_));\n    }\n \
    \   friend DualNumber cos(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::cos(a.value_),-std::sin(a.value_));\n    }\n\
    \    friend DualNumber tan(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        const T v=std::tan(a.value_);\n        return chain(a,v,T{1}+v*v);\n\
    \    }\n    friend DualNumber exp(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        const T v=std::exp(a.value_);\n        return chain(a,v,v);\n   \
    \ }\n    friend DualNumber expm1(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::expm1(a.value_),std::exp(a.value_));\n    }\n\
    \    friend DualNumber log(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::log(a.value_),T{1}/a.value_);\n    }\n    friend\
    \ DualNumber log1p(const DualNumber& a) requires std::floating_point<T> {\n  \
    \      return chain(a,std::log1p(a.value_),T{1}/(T{1}+a.value_));\n    }\n   \
    \ friend DualNumber sqrt(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        const T v=std::sqrt(a.value_);\n        return chain(a,v,T{0.5}/v);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/DualNumber.hpp
  requiredBy:
  - tests/daily_dual_number.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/DualNumber.hpp
layout: document
title: "\u53CC\u5BFE\u6570\u306B\u3088\u308B\u524D\u5411\u304D\u81EA\u52D5\u5FAE\u5206"
---

## 問題

複数の入力に依存する微分可能な式に対して、入力を指定したときの式の値と偏微分を、
式の計算と同時に求める。有限差分の刻み幅を選ぶ必要はない。

## API

- `DualNumber<T,N=1>(value, gradient={})`:
  値と \\(N\\) 個の方向微分を持つ型。勾配省略時は定数。
  `variable(value,direction=0)` は指定成分だけが $1$ の変数を作る。成分番号は 0-indexed、範囲外なら `std::out_of_range`。$N=0$ では値だけを保持し、この関数で変数は作れない。
- `value()` / `gradient()`: 値と方向微分の配列への const 参照を返す。別の `DualNumber` を構築する際は、任意の方向を初期微分ベクトルで指定できる。
- `+` / `-` / `*` / `/`: 和・差・積・商の微分規則を適用する。
  分母は `T` 上で逆元を持ち、`T` の除算がその意味と一致すること。通常の整数の切り捨て除算では、有理数としての微分は得られない。
- `integer_power(x,k)`: 整数べき。符号付き指数は int64_t、符号なし指数は uint64_t まで。
  負の指数には逆元が必要。符号なし指数のオーバーロードは、実際の指数値によらず除算を使わない。除算のない可換環では、指数を符号なし型で渡す。
- T が浮動小数点の場合、sin, cos, tan, exp, expm1, log, log1p, sqrt を
  引数依存の名前探索で非修飾名として呼び出せる。

T のゼロ・単位元と各演算を使う。浮動小数点では領域外の入力、非有限値、丸めを自動で補正しない。
分岐を通る式では実際に選ばれた枝の微分だけを計算する。非微分点を判定する API ではない。

## 計算量

微分方向数 $N>0$ なら、各四則演算・初等関数の時間と空間は $O(N)$。$N=0$ では定数。
整数べきは指数のビット長 $B$（指数0では1）に対し、時間 $O(NB)$。$N=0$ なら $O(B)$。
値と固定長の微分ベクトルを伝播するため、別の計算グラフは保存しない。

## 使用例

~~~cpp
#include "daily/math/DualNumber.hpp"
#include <cassert>
int main() {
    using D=eez::daily::DualNumber<double,2>;
    const auto x=D::variable(3,0),y=D::variable(2,1);
    const auto f=x*x*y+1;
    assert(f.value()==19&&f.gradient()[0]==12&&f.gradient()[1]==9);
}
~~~
