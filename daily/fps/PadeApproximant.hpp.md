---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_pade_approximant.cpp
    title: tests/daily_pade_approximant.cpp
  - icon: ':warning:'
    path: tests/daily_rational64.cpp
    title: tests/daily_rational64.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/PadeApproximant.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PadeApproximant.hpp
  bundledCode: "#line 2 \"daily/fps/PadeApproximant.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PadeApproximant.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Field>\nstruct PadeApproximant {\n    std::vector<Field>\
    \ numerator,denominator; // Low degree first; zero numerator is empty.\n};\n\n\
    // Find normalized Q(0)=1 with deg P<=L, deg Q<=M, and Q*f=P mod x^(L+M+1).\n\
    template<class Field>\nstd::optional<PadeApproximant<Field>> pade_approximant(\n\
    \        std::span<const Field> series,std::size_t L,std::size_t M) {\n    const\
    \ auto max=std::numeric_limits<std::size_t>::max();\n    if (M>max-2||L>max-2-M)\
    \ throw std::length_error(\"Pade degree bounds\");\n    const auto n=L+M+1;\n\
    \    if (series.size()<n) throw std::invalid_argument(\"Pade needs L+M+1 coefficients\"\
    );\n    const Field zero{},one{1};\n    const auto trim=[&](std::vector<Field>&\
    \ p) {\n        while (!p.empty()&&p.back()==zero) p.pop_back();\n    };\n   \
    \ std::vector<Field> r0(n+1),r1(series.first(n).begin(),series.first(n).end());\n\
    \    r0.back()=one;\n    std::vector<Field> q0,q1{one};\n    trim(r1);\n    while\
    \ (r1.size()>L+1) {\n        const Field inv=one/r1.back();\n        // Apply\
    \ each term of the quotient to both halves of the Euclid pair.\n        while\
    \ (r0.size()>=r1.size()) {\n            const auto offset=r0.size()-r1.size();\n\
    \            const Field coefficient=r0.back()*inv;\n            for (std::size_t\
    \ j=0;j<r1.size();++j)\n                r0[offset+j]=r0[offset+j]-coefficient*r1[j];\n\
    \            if (q0.size()<offset+q1.size()) q0.resize(offset+q1.size());\n  \
    \          for (std::size_t j=0;j<q1.size();++j)\n                q0[offset+j]=q0[offset+j]-coefficient*q1[j];\n\
    \            trim(r0);\n        }\n        trim(q0);\n        r0.swap(r1);\n \
    \       q0.swap(q1);\n    }\n    if (q1.empty()||q1.front()==zero) return std::nullopt;\n\
    \    const Field scale=one/q1.front();\n    for (auto& x:r1) x=x*scale;\n    for\
    \ (auto& x:q1) x=x*scale;\n    return PadeApproximant<Field>{std::move(r1),std::move(q1)};\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PadeApproximant.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/PadeApproximant.hpp.html\n#include\
    \ <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class Field>\nstruct PadeApproximant {\n    std::vector<Field> numerator,denominator;\
    \ // Low degree first; zero numerator is empty.\n};\n\n// Find normalized Q(0)=1\
    \ with deg P<=L, deg Q<=M, and Q*f=P mod x^(L+M+1).\ntemplate<class Field>\nstd::optional<PadeApproximant<Field>>\
    \ pade_approximant(\n        std::span<const Field> series,std::size_t L,std::size_t\
    \ M) {\n    const auto max=std::numeric_limits<std::size_t>::max();\n    if (M>max-2||L>max-2-M)\
    \ throw std::length_error(\"Pade degree bounds\");\n    const auto n=L+M+1;\n\
    \    if (series.size()<n) throw std::invalid_argument(\"Pade needs L+M+1 coefficients\"\
    );\n    const Field zero{},one{1};\n    const auto trim=[&](std::vector<Field>&\
    \ p) {\n        while (!p.empty()&&p.back()==zero) p.pop_back();\n    };\n   \
    \ std::vector<Field> r0(n+1),r1(series.first(n).begin(),series.first(n).end());\n\
    \    r0.back()=one;\n    std::vector<Field> q0,q1{one};\n    trim(r1);\n    while\
    \ (r1.size()>L+1) {\n        const Field inv=one/r1.back();\n        // Apply\
    \ each term of the quotient to both halves of the Euclid pair.\n        while\
    \ (r0.size()>=r1.size()) {\n            const auto offset=r0.size()-r1.size();\n\
    \            const Field coefficient=r0.back()*inv;\n            for (std::size_t\
    \ j=0;j<r1.size();++j)\n                r0[offset+j]=r0[offset+j]-coefficient*r1[j];\n\
    \            if (q0.size()<offset+q1.size()) q0.resize(offset+q1.size());\n  \
    \          for (std::size_t j=0;j<q1.size();++j)\n                q0[offset+j]=q0[offset+j]-coefficient*q1[j];\n\
    \            trim(r0);\n        }\n        trim(q0);\n        r0.swap(r1);\n \
    \       q0.swap(q1);\n    }\n    if (q1.empty()||q1.front()==zero) return std::nullopt;\n\
    \    const Field scale=one/q1.front();\n    for (auto& x:r1) x=x*scale;\n    for\
    \ (auto& x:q1) x=x*scale;\n    return PadeApproximant<Field>{std::move(r1),std::move(q1)};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/PadeApproximant.hpp
  requiredBy:
  - tests/daily_rational64.cpp
  - tests/daily_pade_approximant.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/PadeApproximant.hpp
layout: document
title: "Pad\xE9 \u8FD1\u4F3C"
---

## 問題

体上の形式的冪級数の先頭 $L+M+1$ 項に対して、
次数がそれぞれ $L,M$ 以下の多項式 $P,Q$ を求める。
$Q(0)=1$ として、$P/Q$ の展開が与えられた係数と指定次数まで一致することを要求する。

## API

`pade_approximant<Field>(series, L, M)`:
低次順の `std::span<const Field>` を渡す。必要な $N=L+M+1$ 項より後ろは読まない。次数上限の和から内部寸法を表せない場合は `std::length_error`。
結果は `std::optional<PadeApproximant<Field>>`。`numerator` と `denominator` は低次順、末尾の零は除く。
零多項式の分子は空列。分母の定数項を 1 にできる解がなければ std::nullopt。
入力係数が足りなければ std::invalid_argument。

`Field` は既定構築が零元である厳密な体を想定し、逆元には `Field{1}/a` を使う。浮動小数点や合成数を法とする一般の剰余環は対象外。
要求する次数はあくまで上限で、解の次数が下がる場合もある。
解が複数あっても同じ有理関数を表す。分子・分母の最大公約数による約分や、各次数上限に達する解を保証する API ではない。

## 計算量

$N=L+M+1$ として、素朴な多項式除算による拡張 Euclid 法で
体演算 $O(N^2)$、補助空間 $O(N)$。

$(x^N,0),(f,1)$ から出発し、各組 $(R,S)$ が
$R\equiv Sf\pmod{x^N}$ を満たすように多項式除算を行う。
余りの次数が初めて $L$ 以下になったとき、直前の余りの次数を使うと
対応する $S$ の次数は $M$ 以下になる。
任意の条件を満たす組とこの組の交差積は $x^N$ の倍数かつ次数 $N$ 未満なのでゼロ。
連続する Euclid の二組は初期の二組と同じ基底を張るため、任意の解は選んだ組の多項式倍になる。
したがって $S(0)=0$ なら正規化できる解はない。

## 使用例

~~~cpp
#include "daily/fps/PadeApproximant.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<998244353>;
    const std::vector<F> f={1,2,4,8};
    const auto result=eez::daily::pade_approximant<F>(f,0,1);
    assert(result&&result->numerator==std::vector<F>{1});
    assert((result->denominator==std::vector<F>{1,-2}));
}
~~~
