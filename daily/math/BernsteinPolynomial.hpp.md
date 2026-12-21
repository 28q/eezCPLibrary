---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_alias_bernstein.cpp
    title: tests/daily_alias_bernstein.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BernsteinPolynomial.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BernsteinPolynomial.hpp
  bundledCode: "#line 2 \"daily/math/BernsteinPolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BernsteinPolynomial.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Field>\nclass BernsteinPolynomial {\n    std::vector<Field> b_;\n    using Poly=BernsteinPolynomial;\n\
    \n    static void blend(std::vector<Field>& row,std::size_t width,const Field&\
    \ t) {\n        const Field s=Field{1}-t;\n        for (std::size_t i=0;i+1<width;++i)\
    \ row[i]=s*row[i]+t*row[i+1];\n    }\n\npublic:\n    explicit BernsteinPolynomial(std::vector<Field>\
    \ b):b_(std::move(b)) {\n        if (b_.empty()) throw std::invalid_argument(\"\
    Bernstein needs at least one coefficient\");\n    }\n\n    // The basis degree\
    \ n is the number of supplied coefficients minus one.\n    static Poly from_power(std::span<const\
    \ Field> power) {\n        if (power.empty()) throw std::invalid_argument(\"Bernstein\
    \ needs at least one coefficient\");\n        const auto n=power.size()-1;\n \
    \       std::vector<Field> b(power.size()),inv(n+1);\n        for (std::size_t\
    \ j=1;j<=n;++j) inv[j]=Field{1}/Field(j);\n        for (std::size_t k=0;k<=n;++k)\
    \ {\n            Field ratio{1};\n            b[k]=power[0];\n            for\
    \ (std::size_t j=0;j<k;++j) {\n                ratio=ratio*Field(k-j)*inv[n-j];\n\
    \                b[k]=b[k]+ratio*power[j+1];\n            }\n        }\n     \
    \   return Poly(std::move(b));\n    }\n\n    const auto& coefficients() const\
    \ noexcept { return b_; }\n\n    std::vector<Field> to_power() const {\n     \
    \   auto row=b_;\n        const auto n=b_.size()-1;\n        std::vector<Field>\
    \ power(b_.size());\n        Field binom{1};\n        for (std::size_t j=0;j<=n;++j)\
    \ {\n            power[j]=binom*row[0];\n            for (std::size_t i=0;i<n-j;++i)\
    \ row[i]=row[i+1]-row[i];\n            if (j<n) binom=binom*Field(n-j)/Field(j+1);\n\
    \        }\n        return power;\n    }\n\n    Field evaluate(const Field& t)\
    \ const {\n        auto row=b_;\n        for (std::size_t width=row.size();width>1;--width)\
    \ blend(row,width,t);\n        return row.front();\n    }\n\n    // Return p(t*u)\
    \ and p(t+(1-t)*u), each in the original basis degree.\n    std::pair<Poly,Poly>\
    \ split(const Field& t) const {\n        auto row=b_;\n        std::vector<Field>\
    \ l(b_.size()),r(b_.size());\n        for (std::size_t width=row.size();width>0;--width)\
    \ {\n            l[row.size()-width]=row.front();\n            r[width-1]=row[width-1];\n\
    \            blend(row,width,t);\n        }\n        return {Poly(std::move(l)),Poly(std::move(r))};\n\
    \    }\n\n    Poly derivative() const {\n        const auto n=b_.size()-1;\n \
    \       if (!n) return Poly({Field{}});\n        std::vector<Field> d(n);\n  \
    \      for (std::size_t i=0;i<n;++i) d[i]=Field(n)*(b_[i+1]-b_[i]);\n        return\
    \ Poly(std::move(d));\n    }\n\n    // For real ordered coefficients this interval\
    \ contains every p(t), 0<=t<=1.\n    std::pair<Field,Field> coefficient_bounds()\
    \ const {\n        const auto [l,r]=std::minmax_element(b_.begin(),b_.end());\n\
    \        return {*l,*r};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BernsteinPolynomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BernsteinPolynomial.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Field>\nclass BernsteinPolynomial {\n    std::vector<Field> b_;\n    using Poly=BernsteinPolynomial;\n\
    \n    static void blend(std::vector<Field>& row,std::size_t width,const Field&\
    \ t) {\n        const Field s=Field{1}-t;\n        for (std::size_t i=0;i+1<width;++i)\
    \ row[i]=s*row[i]+t*row[i+1];\n    }\n\npublic:\n    explicit BernsteinPolynomial(std::vector<Field>\
    \ b):b_(std::move(b)) {\n        if (b_.empty()) throw std::invalid_argument(\"\
    Bernstein needs at least one coefficient\");\n    }\n\n    // The basis degree\
    \ n is the number of supplied coefficients minus one.\n    static Poly from_power(std::span<const\
    \ Field> power) {\n        if (power.empty()) throw std::invalid_argument(\"Bernstein\
    \ needs at least one coefficient\");\n        const auto n=power.size()-1;\n \
    \       std::vector<Field> b(power.size()),inv(n+1);\n        for (std::size_t\
    \ j=1;j<=n;++j) inv[j]=Field{1}/Field(j);\n        for (std::size_t k=0;k<=n;++k)\
    \ {\n            Field ratio{1};\n            b[k]=power[0];\n            for\
    \ (std::size_t j=0;j<k;++j) {\n                ratio=ratio*Field(k-j)*inv[n-j];\n\
    \                b[k]=b[k]+ratio*power[j+1];\n            }\n        }\n     \
    \   return Poly(std::move(b));\n    }\n\n    const auto& coefficients() const\
    \ noexcept { return b_; }\n\n    std::vector<Field> to_power() const {\n     \
    \   auto row=b_;\n        const auto n=b_.size()-1;\n        std::vector<Field>\
    \ power(b_.size());\n        Field binom{1};\n        for (std::size_t j=0;j<=n;++j)\
    \ {\n            power[j]=binom*row[0];\n            for (std::size_t i=0;i<n-j;++i)\
    \ row[i]=row[i+1]-row[i];\n            if (j<n) binom=binom*Field(n-j)/Field(j+1);\n\
    \        }\n        return power;\n    }\n\n    Field evaluate(const Field& t)\
    \ const {\n        auto row=b_;\n        for (std::size_t width=row.size();width>1;--width)\
    \ blend(row,width,t);\n        return row.front();\n    }\n\n    // Return p(t*u)\
    \ and p(t+(1-t)*u), each in the original basis degree.\n    std::pair<Poly,Poly>\
    \ split(const Field& t) const {\n        auto row=b_;\n        std::vector<Field>\
    \ l(b_.size()),r(b_.size());\n        for (std::size_t width=row.size();width>0;--width)\
    \ {\n            l[row.size()-width]=row.front();\n            r[width-1]=row[width-1];\n\
    \            blend(row,width,t);\n        }\n        return {Poly(std::move(l)),Poly(std::move(r))};\n\
    \    }\n\n    Poly derivative() const {\n        const auto n=b_.size()-1;\n \
    \       if (!n) return Poly({Field{}});\n        std::vector<Field> d(n);\n  \
    \      for (std::size_t i=0;i<n;++i) d[i]=Field(n)*(b_[i+1]-b_[i]);\n        return\
    \ Poly(std::move(d));\n    }\n\n    // For real ordered coefficients this interval\
    \ contains every p(t), 0<=t<=1.\n    std::pair<Field,Field> coefficient_bounds()\
    \ const {\n        const auto [l,r]=std::minmax_element(b_.begin(),b_.end());\n\
    \        return {*l,*r};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/BernsteinPolynomial.hpp
  requiredBy:
  - tests/daily_alias_bernstein.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/BernsteinPolynomial.hpp
layout: document
title: "Bernstein \u57FA\u5E95\u306E\u591A\u9805\u5F0F\u30FB\u90E8\u5206\u533A\u9593\
  \u5206\u5272"
---

## 問題

1 変数多項式に対して Bernstein 基底と単項式基底を変換し、指定点で分割した二つの多項式や微分を求める。

## API

- `BernsteinPolynomial<Field>(b)`: $n=b.size()-1$ とし、低い添字順の非空ベクトルを値渡しする。空は `std::invalid_argument`。
  $\sum_{k=0}^n b_k\binom nk t^k(1-t)^{n-k}$ を表す。係数の末尾が0でも基底次数 $n$ は長さから決める。`coefficients()` は入力した基底の係数列への定数参照。
- `from_power(a)` / `to_power()`: 単項式基底と相互変換。長さは維持し係数は低次数から並べる。
  この二操作だけは型の `/` で $1,\dots,n$ を割れることが必要。`from_power` に空入力は渡せない。通常の整数除算では一般に変換できない。
- `evaluate(t)` / `split(t)` / `derivative()`: 評価、$p(tu),p(t+(1-t)u)$ のペア、変数の微分。
  分割した2つの多項式も元と同じ基底次数で、座標は新変数 $u$。評価・分割は $t$ を $[0,1]$ に制限しない。微分は元の変数についてで、定数なら係数1個の零多項式を返す。
- `coefficient_bounds()`: 係数の最小・最大。実数上の $t\in[0,1]$ では多項式の値を挟む。
  浮動小数点の丸め誤差を含めた厳密区間ではない。

## 計算量

係数数 $N=n+1$ に対して、各基底変換、評価、分割は $O(N^2)$。
微分・係数境界は $O(N)$、補助空間は $O(N)$。
分割には de Casteljau の補間三角形の両端を使い、単項式基底に戻す必要はない。
実区間では Bernstein 基底が非負で総和 1 なので、係数境界が値の境界になる。

## 使用例

~~~cpp
#include "daily/math/BernsteinPolynomial.hpp"
#include <cassert>
int main() {
    const eez::daily::BernsteinPolynomial<double> p({0,0,1});
    const auto [left,right]=p.split(0.5);
    assert(left.evaluate(1)==0.25&&right.evaluate(0)==0.25);
}
~~~
