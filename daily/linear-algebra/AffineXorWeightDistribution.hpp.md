---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_affine_xor_weight.cpp
    title: tests/daily_affine_xor_weight.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorWeightDistribution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AffineXorWeightDistribution.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/AffineXorWeightDistribution.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorWeightDistribution.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nnamespace xor_weight_detail\
    \ {\n\nusing U=std::uint64_t;\nusing I=std::int64_t;\n\n// Arithmetic modulo 2^128\
    \ for signed 64-by-32-bit products.\nstruct Sum {\n    U lo=0,hi=0;\n    void\
    \ add_product(I a,I b) noexcept {\n        const U x=static_cast<U>(a<0?-a:a),y=static_cast<U>(b<0?-b:b);\n\
    \        const U p0=(x&0xffffffffULL)*y,p1=(x>>32)*y;\n        const U low=p0+(p1<<32),high=(p1>>32)+(low<p0);\n\
    \        if ((a<0)==(b<0)) {\n            const U next=lo+low;\n            hi+=high+(next<lo);\n\
    \            lo=next;\n        } else {\n            hi-=high+(lo<low);\n    \
    \        lo-=low;\n        }\n    }\n    U divided(unsigned shift) const noexcept\
    \ {\n        return shift?(lo>>shift)|(hi<<(64-shift)):lo;\n    }\n};\n\ntemplate<class\
    \ Callback>\nvoid gray(std::span<const U> basis,U x,Callback visit) {\n    visit(x);\n\
    \    for (U i=1;i<(U{1}<<basis.size());++i) {\n        x^=basis[std::countr_zero(i)];\n\
    \        visit(x);\n    }\n}\n\n} // namespace xor_weight_detail\n\n// Result[k]\
    \ counts distinct vectors of weight k in offset XOR span(generators).\ninline\
    \ std::vector<std::uint64_t> affine_xor_weight_distribution(\n        unsigned\
    \ width,std::span<const std::uint64_t> generators,\n        std::uint64_t offset=0,unsigned\
    \ max_enumeration_bits=22) {\n    using namespace xor_weight_detail;\n    if (width>64||(width<64&&(offset>>width)))\
    \ throw std::invalid_argument(\"XOR weight width\");\n    std::array<U,64> pivots{};\n\
    \    std::vector<U> basis;\n    for (auto x:generators) {\n        if (width<64&&(x>>width))\
    \ throw std::invalid_argument(\"XOR generator does not fit\");\n        while\
    \ (x) {\n            const auto i=std::bit_width(x)-1;\n            if (pivots[i])\
    \ x^=pivots[i];\n            else { pivots[i]=x;basis.push_back(x);break; }\n\
    \        }\n    }\n    const auto rank=static_cast<unsigned>(basis.size()),codim=width-rank;\n\
    \    if ((rank<codim?rank:codim)>max_enumeration_bits)\n        throw std::length_error(\"\
    XOR weight enumeration budget\");\n    std::vector<U> result(width+1);\n    if\
    \ (rank<=codim) {\n        gray(basis,offset,[&](U x){++result[std::popcount(x)];});\n\
    \        return result;\n    }\n\n    std::vector<U> dual;\n    for (unsigned\
    \ i=0;i<width;++i) if (!pivots[i]) {\n        U x=U{1}<<i;\n        for (unsigned\
    \ j=0;j<width;++j)\n            if (pivots[j]&&std::popcount(pivots[j]&x)%2) x^=U{1}<<j;\n\
    \        dual.push_back(x);\n    }\n    std::array<I,65> signed_counts{},row{};\n\
    \    gray(dual,0,[&](U x){\n        signed_counts[std::popcount(x)]+=std::popcount(x&offset)%2?-1:1;\n\
    \    });\n    // row[j] = [z^j](1-z)^i (1+z)^(width-i) for the current dual weight\
    \ i.\n    row[0]=1;\n    for (unsigned i=1;i<=width;++i)\n        for (unsigned\
    \ j=i;j>0;--j) row[j]+=row[j-1];\n    std::array<Sum,65> sums{};\n    for (unsigned\
    \ i=0;i<=width;++i) {\n        if (signed_counts[i])\n            for (unsigned\
    \ j=0;j<=width;++j) sums[j].add_product(row[j],signed_counts[i]);\n        if\
    \ (i==width) break;\n        auto previous=row[0];\n        for (unsigned j=1;j<=width;++j)\
    \ {\n            const auto old=row[j];\n            row[j]=row[j]-previous-row[j-1];\n\
    \            previous=old;\n        }\n    }\n    for (unsigned j=0;j<=width;++j)\
    \ result[j]=sums[j].divided(codim);\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AffineXorWeightDistribution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorWeightDistribution.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nnamespace xor_weight_detail\
    \ {\n\nusing U=std::uint64_t;\nusing I=std::int64_t;\n\n// Arithmetic modulo 2^128\
    \ for signed 64-by-32-bit products.\nstruct Sum {\n    U lo=0,hi=0;\n    void\
    \ add_product(I a,I b) noexcept {\n        const U x=static_cast<U>(a<0?-a:a),y=static_cast<U>(b<0?-b:b);\n\
    \        const U p0=(x&0xffffffffULL)*y,p1=(x>>32)*y;\n        const U low=p0+(p1<<32),high=(p1>>32)+(low<p0);\n\
    \        if ((a<0)==(b<0)) {\n            const U next=lo+low;\n            hi+=high+(next<lo);\n\
    \            lo=next;\n        } else {\n            hi-=high+(lo<low);\n    \
    \        lo-=low;\n        }\n    }\n    U divided(unsigned shift) const noexcept\
    \ {\n        return shift?(lo>>shift)|(hi<<(64-shift)):lo;\n    }\n};\n\ntemplate<class\
    \ Callback>\nvoid gray(std::span<const U> basis,U x,Callback visit) {\n    visit(x);\n\
    \    for (U i=1;i<(U{1}<<basis.size());++i) {\n        x^=basis[std::countr_zero(i)];\n\
    \        visit(x);\n    }\n}\n\n} // namespace xor_weight_detail\n\n// Result[k]\
    \ counts distinct vectors of weight k in offset XOR span(generators).\ninline\
    \ std::vector<std::uint64_t> affine_xor_weight_distribution(\n        unsigned\
    \ width,std::span<const std::uint64_t> generators,\n        std::uint64_t offset=0,unsigned\
    \ max_enumeration_bits=22) {\n    using namespace xor_weight_detail;\n    if (width>64||(width<64&&(offset>>width)))\
    \ throw std::invalid_argument(\"XOR weight width\");\n    std::array<U,64> pivots{};\n\
    \    std::vector<U> basis;\n    for (auto x:generators) {\n        if (width<64&&(x>>width))\
    \ throw std::invalid_argument(\"XOR generator does not fit\");\n        while\
    \ (x) {\n            const auto i=std::bit_width(x)-1;\n            if (pivots[i])\
    \ x^=pivots[i];\n            else { pivots[i]=x;basis.push_back(x);break; }\n\
    \        }\n    }\n    const auto rank=static_cast<unsigned>(basis.size()),codim=width-rank;\n\
    \    if ((rank<codim?rank:codim)>max_enumeration_bits)\n        throw std::length_error(\"\
    XOR weight enumeration budget\");\n    std::vector<U> result(width+1);\n    if\
    \ (rank<=codim) {\n        gray(basis,offset,[&](U x){++result[std::popcount(x)];});\n\
    \        return result;\n    }\n\n    std::vector<U> dual;\n    for (unsigned\
    \ i=0;i<width;++i) if (!pivots[i]) {\n        U x=U{1}<<i;\n        for (unsigned\
    \ j=0;j<width;++j)\n            if (pivots[j]&&std::popcount(pivots[j]&x)%2) x^=U{1}<<j;\n\
    \        dual.push_back(x);\n    }\n    std::array<I,65> signed_counts{},row{};\n\
    \    gray(dual,0,[&](U x){\n        signed_counts[std::popcount(x)]+=std::popcount(x&offset)%2?-1:1;\n\
    \    });\n    // row[j] = [z^j](1-z)^i (1+z)^(width-i) for the current dual weight\
    \ i.\n    row[0]=1;\n    for (unsigned i=1;i<=width;++i)\n        for (unsigned\
    \ j=i;j>0;--j) row[j]+=row[j-1];\n    std::array<Sum,65> sums{};\n    for (unsigned\
    \ i=0;i<=width;++i) {\n        if (signed_counts[i])\n            for (unsigned\
    \ j=0;j<=width;++j) sums[j].add_product(row[j],signed_counts[i]);\n        if\
    \ (i==width) break;\n        auto previous=row[0];\n        for (unsigned j=1;j<=width;++j)\
    \ {\n            const auto old=row[j];\n            row[j]=row[j]-previous-row[j-1];\n\
    \            previous=old;\n        }\n    }\n    for (unsigned j=0;j<=width;++j)\
    \ result[j]=sums[j].divided(codim);\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/AffineXorWeightDistribution.hpp
  requiredBy:
  - tests/daily_affine_xor_weight.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/AffineXorWeightDistribution.hpp
layout: document
title: "\u30A2\u30D5\u30A3\u30F3 XOR \u7A7A\u9593\u306E\u30CF\u30DF\u30F3\u30B0\u91CD\
  \u307F\u5206\u5E03"
---

## 問題

固定ビット幅の生成元列とオフセットに対して、任意の生成元の XOR に
オフセットを加えて得られる異なるビット列を、1 の個数ごとに数える。
同じビット列を得る生成元の選び方が複数あっても、一回だけ数える。

## API

`affine_xor_weight_distribution(width, generators, offset=0, max_enumeration_bits=22)`:
ビット幅は 0〜64。生成元とオフセットは uint64_t で、上位の範囲外ビットはゼロであること。
結果の添字 \\(k\\) は重み \\(k\\) の厳密な個数で、結果は幅 + 1 要素。
全空間では総数が \\(2^{64}\\) になるが、個々の重みの個数は uint64_t に収まる。

階数を \\(r\\)、余次元を \\(c\\) として、\\(\min(r,c)\\) が予算を超えると std::length_error。
不正な幅や上位ビットがあれば std::invalid_argument。

## 計算量

幅 \\(W\\)、生成元数 \\(N\\)、\\(s=\min(r,c)\\) に対して、
$W>0$ では時間 $O(NW+W^2+2^s)$、補助領域 $O(W)$。$W=0$ でも生成元は検査するため、空でない入力では $O(N)$ 時間、領域は定数。
階数が小さければ独立な基底の XOR を Gray 符号順に列挙する。
余次元が小さければ直交補空間 \\(C^\perp\\) を列挙し、アフィンオフセット \\(v\\) の符号を用いて
MacWilliams の公式

\\[
\sum_{x\in v+C} z^{|x|}
=2^{-c}\sum_{u\in C^\perp}(-1)^{u\cdot v}(1-z)^{|u|}(1+z)^{W-|u|}
\\]

の各係数を求める。符号付き中間和は標準の uint64_t 2 語で計算する。
この方法は高階数かつ高余次元の一般の場合を高速にするものではない。

## 使用例

~~~cpp
#include "daily/linear-algebra/AffineXorWeightDistribution.hpp"
#include <cassert>
int main() {
    const std::uint64_t g[]={3,5,6};
    const auto even=eez::daily::affine_xor_weight_distribution(3,g);
    assert((even==std::vector<std::uint64_t>{1,0,3,0}));
}
~~~
