---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/AffineXorMap.hpp
    title: "\u30D3\u30C3\u30C8\u5217\u4E0A\u306E\u30A2\u30D5\u30A3\u30F3 XOR \u5199\
      \u50CF"
  - icon: ':warning:'
    path: daily/math/BinaryExtensionField.hpp
    title: "\u4E8C\u5143\u62E1\u5927\u4F53\u306E\u6F14\u7B97\u3068\u4E8C\u6B21\u65B9\
      \u7A0B\u5F0F"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/binary_field_affine_plan.cpp
    title: tests/binary_field_affine_plan.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BinaryFieldAffinePlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinaryFieldAffinePlan.hpp
  bundledCode: "#line 2 \"daily/math/BinaryFieldAffinePlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BinaryFieldAffinePlan.hpp.html\n\
    #line 2 \"daily/math/BinaryExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BinaryExtensionField.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <optional>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily {\n\n// Polynomial-basis GF(2^degree); the\
    \ leading monomial of the modulus is implicit.\nclass BinaryExtensionField {\n\
    public:\n    using Word=std::uint64_t;\nprivate:\n    unsigned degree_;\n    Word\
    \ lower_,mask_,top_;\n    std::array<Word,64> artin_basis_{},artin_witness_{};\n\
    \n    static Word rem(Word a,Word b) {\n        const auto db=std::bit_width(b);\n\
    \        for(auto da=std::bit_width(a);da>=db;da=std::bit_width(a))\n        \
    \    a^=b<<(da-db);\n        return a;\n    }\n    static Word gcd(Word a,Word\
    \ b) {\n        while(b) { const auto r=rem(a,b);a=b;b=r; }\n        return a;\n\
    \    }\n\n    Word modulus_remainder(Word b) const {\n        if(b==1) return\
    \ 0;\n        const auto lead=Word{1}<<(std::bit_width(b)-1);\n        Word x=1;\n\
    \        for(unsigned i=0;i<degree_;++i) {\n            x<<=1;\n            if(x&lead)\
    \ x^=b;\n        }\n        return x^rem(lower_,b);\n    }\n\n    Word times(Word\
    \ a,Word b) const {\n        Word c=0;\n        while(b) {\n            if(b&1)\
    \ c^=a;\n            b>>=1;\n            const bool reduce=(a&top_)!=0;\n    \
    \        a=(a<<1)&mask_;\n            if(reduce) a^=lower_;\n        }\n     \
    \   return c;\n    }\n\n    bool irreducible() const {\n        const Word x=degree_==1?lower_:2;\n\
    \        Word f=x;\n        for(unsigned i=1;i<=degree_;++i) {\n            f=times(f,f);\n\
    \            if(i<=degree_/2) {\n                const auto d=f^x;\n         \
    \       if(!d || gcd(d,modulus_remainder(d))!=1) return false;\n            }\n\
    \        }\n        return f==x;\n    }\n\n    void check(Word a) const {\n  \
    \      if(a&~mask_) throw std::invalid_argument(\"noncanonical binary field element\"\
    );\n    }\n\npublic:\n    BinaryExtensionField(unsigned degree,Word lower) : degree_(degree),lower_(lower)\
    \ {\n        if(!degree || degree>64) throw std::invalid_argument(\"invalid binary\
    \ field degree\");\n        mask_=degree==64?~Word{0}:(Word{1}<<degree)-1;\n \
    \       top_=Word{1}<<(degree-1);\n        if((lower&~mask_) || !irreducible())\
    \ throw std::invalid_argument(\"reducible binary field polynomial\");\n      \
    \  for(unsigned j=0;j<degree;++j) {\n            Word w=Word{1}<<j, z=times(w,w)^w;\n\
    \            while(z) {\n                const auto k=std::bit_width(z)-1;\n \
    \               if(!artin_basis_[k]) {\n                    artin_basis_[k]=z;\n\
    \                    artin_witness_[k]=w;\n                    break;\n      \
    \          }\n                z^=artin_basis_[k];\n                w^=artin_witness_[k];\n\
    \            }\n        }\n    }\n\n    unsigned degree() const { return degree_;\
    \ }\n    Word add(Word a,Word b) const { check(a);check(b);return a^b; }\n   \
    \ Word multiply(Word a,Word b) const { check(a);check(b);return times(a,b); }\n\
    \    Word power(Word a,Word e) const {\n        check(a);\n        Word r=1;\n\
    \        while(e) {\n            if(e&1) r=times(r,a);\n            e>>=1;\n \
    \           if(e) a=times(a,a);\n        }\n        return r;\n    }\n    Word\
    \ inverse(Word a) const {\n        check(a);\n        if(!a) throw std::domain_error(\"\
    zero has no field inverse\");\n        return power(a,mask_-1);\n    }\n    Word\
    \ trace(Word a) const {\n        check(a);\n        Word tr=a;\n        for(unsigned\
    \ i=1;i<degree_;++i) { a=times(a,a);tr^=a; }\n        return tr;\n    }\n    std::optional<Word>\
    \ solve_artin_schreier(Word a) const {\n        check(a);\n        Word x=0;\n\
    \        while(a) {\n            const auto j=std::bit_width(a)-1;\n         \
    \   if(!artin_basis_[j]) return std::nullopt;\n            a^=artin_basis_[j];\n\
    \            x^=artin_witness_[j];\n        }\n        return x;\n    }\n};\n\
    }  // namespace eez::daily\n#line 2 \"daily/linear-algebra/AffineXorMap.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorMap.hpp.html\n\
    #line 5 \"daily/linear-algebra/AffineXorMap.hpp\"\n#include <cstddef>\n#line 9\
    \ \"daily/linear-algebra/AffineXorMap.hpp\"\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass AffineXorMap {\n    using U=std::uint64_t;\n\
    \    std::vector<U> columns_;\n    U offset_;\n\n    bool fits(U x) const noexcept\
    \ { return width()==64||(x>>width())==0; }\n    U linear(U x) const noexcept {\n\
    \        U y=0;\n        for (;x;x&=x-1) y^=columns_[std::countr_zero(x)];\n \
    \       return y;\n    }\n\n    struct Reduction {\n        std::array<U,64> pivot{},source{};\n\
    \        std::size_t rank=0;\n    };\n\n    Reduction reduce() const noexcept\
    \ {\n        Reduction r;\n        for (std::size_t i=0;i<width();++i) {\n   \
    \         U x=columns_[i],witness=U{1}<<i;\n            while (x) {\n        \
    \        const auto p=std::bit_width(x)-1;\n                if (r.pivot[p]) {\
    \ x^=r.pivot[p];witness^=r.source[p]; }\n                else { r.pivot[p]=x;r.source[p]=witness;++r.rank;break;\
    \ }\n            }\n        }\n        return r;\n    }\n\npublic:\n    // columns[i]\
    \ is the image of the i-th one-hot bit under the linear part.\n    explicit AffineXorMap(std::vector<U>\
    \ columns,U offset=0):\n        columns_(std::move(columns)),offset_(offset) {\n\
    \        if (width()>64||!fits(offset_)) throw std::invalid_argument(\"invalid\
    \ XOR map width or offset\");\n        for (const auto x:columns_) if (!fits(x))\
    \ throw std::invalid_argument(\"XOR map column outside width\");\n    }\n\n  \
    \  static AffineXorMap identity(std::size_t width) {\n        if (width>64) throw\
    \ std::invalid_argument(\"invalid XOR map width\");\n        std::vector<U> images(width);\n\
    \        for (std::size_t i=0;i<width;++i) images[i]=U{1}<<i;\n        return\
    \ AffineXorMap(std::move(images));\n    }\n\n    std::size_t width() const noexcept\
    \ { return columns_.size(); }\n    U offset() const noexcept { return offset_;\
    \ }\n    const auto& columns() const noexcept { return columns_; }\n\n    U apply(U\
    \ x) const {\n        if (!fits(x)) throw std::out_of_range(\"XOR map argument\
    \ outside width\");\n        return linear(x)^offset_;\n    }\n\n    // this.compose(inner).apply(x)\
    \ == this->apply(inner.apply(x)).\n    AffineXorMap compose(const AffineXorMap&\
    \ inner) const {\n        if (width()!=inner.width()) throw std::invalid_argument(\"\
    XOR map widths differ\");\n        std::vector<U> images;\n        images.reserve(width());\n\
    \        for (const auto x:inner.columns_) images.push_back(linear(x));\n    \
    \    return AffineXorMap(std::move(images),linear(inner.offset_)^offset_);\n \
    \   }\n\n    AffineXorMap power(U k) const {\n        auto result=identity(width()),base=*this;\n\
    \        while (k) {\n            if (k&1) result=result.compose(base);\n    \
    \        k>>=1;\n            if (k) base=base.compose(base);\n        }\n    \
    \    return result;\n    }\n\n    std::size_t rank() const noexcept { return reduce().rank;\
    \ }\n\n    std::optional<AffineXorMap> inverse() const {\n        const auto r=reduce();\n\
    \        if (r.rank!=width()) return std::nullopt;\n        std::vector<U> images(width());\n\
    \        for (std::size_t i=0;i<width();++i) {\n            U x=U{1}<<i;\n   \
    \         while (x) {\n                const auto p=std::bit_width(x)-1;\n   \
    \             x^=r.pivot[p];\n                images[i]^=r.source[p];\n      \
    \      }\n        }\n        AffineXorMap inv(std::move(images));\n        inv.offset_=inv.linear(offset_);\n\
    \        return inv;\n    }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/math/BinaryFieldAffinePlan.hpp\"\
    \n#include <span>\n#line 13 \"daily/math/BinaryFieldAffinePlan.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Compile c + sum_i a[i] * x^(2^i) into an affine XOR map in\
    \ polynomial coordinates.\nclass BinaryFieldAffinePlan {\npublic:\n    using Word\
    \ = BinaryExtensionField::Word;\n\nprivate:\n    AffineXorMap map_;\n    std::array<Word,\
    \ 64> pivot_{}, source_{};\n    std::vector<Word> kernel_;\n\n    static AffineXorMap\
    \ compile(const BinaryExtensionField& f, std::span<const Word> a, Word c) {\n\
    \        const unsigned b = f.degree();\n        std::vector<Word> folded(b),\
    \ columns(b);\n        // Frobenius^b is the identity. Check each coefficient\
    \ even if it will cancel.\n        for (std::size_t i = 0; i < a.size(); ++i)\
    \ {\n            auto& slot = folded[i % b];\n            slot = f.add(slot, a[i]);\n\
    \        }\n        std::size_t terms = folded.size();\n        while (terms &&\
    \ !folded[terms - 1]) --terms;\n        for (unsigned j = 0; j < b; ++j) {\n \
    \           Word x = Word{1} << j;\n            for (std::size_t i = 0; i < terms;\
    \ ++i) {\n                if (folded[i]) columns[j] ^= f.multiply(folded[i], x);\n\
    \                if (i + 1 < terms) x = f.multiply(x, x);\n            }\n   \
    \     }\n        return AffineXorMap(std::move(columns), c);\n    }\n\npublic:\n\
    \    BinaryFieldAffinePlan(const BinaryExtensionField& field, std::span<const\
    \ Word> a, Word c = 0)\n        : map_(compile(field, a, c)) {\n        for (std::size_t\
    \ i = 0; i < map_.width(); ++i) {\n            Word y = map_.columns()[i], s =\
    \ Word{1} << i;\n            while (y) {\n                const auto p = std::bit_width(y)\
    \ - 1;\n                if (!pivot_[p]) { pivot_[p] = y; source_[p] = s; break;\
    \ }\n                y ^= pivot_[p];\n                s ^= source_[p];\n     \
    \       }\n            if (!y) kernel_.push_back(s); // Bit i is new, so the relations\
    \ are independent.\n        }\n    }\n\n    const AffineXorMap& affine_map() const\
    \ { return map_; }\n    Word apply(Word x) const { return map_.apply(x); }\n \
    \   std::size_t rank() const { return map_.width() - kernel_.size(); }\n    std::span<const\
    \ Word> kernel_basis() const { return kernel_; }\n\n    // All x with L(x)=y are\
    \ one_preimage(y) XOR span(kernel_basis()).\n    std::optional<Word> one_preimage(Word\
    \ y) const {\n        if (map_.width() < 64 && (y >> map_.width()))\n        \
    \    throw std::out_of_range(\"binary affine target outside field\");\n      \
    \  y ^= map_.offset();\n        Word x = 0;\n        while (y) {\n           \
    \ const auto p = std::bit_width(y) - 1;\n            if (!pivot_[p]) return std::nullopt;\n\
    \            y ^= pivot_[p];\n            x ^= source_[p];\n        }\n      \
    \  return x;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinaryFieldAffinePlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BinaryFieldAffinePlan.hpp.html\n\
    #include \"BinaryExtensionField.hpp\"\n#include \"../linear-algebra/AffineXorMap.hpp\"\
    \n#include <array>\n#include <bit>\n#include <cstddef>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Compile c + sum_i a[i] * x^(2^i) into an affine\
    \ XOR map in polynomial coordinates.\nclass BinaryFieldAffinePlan {\npublic:\n\
    \    using Word = BinaryExtensionField::Word;\n\nprivate:\n    AffineXorMap map_;\n\
    \    std::array<Word, 64> pivot_{}, source_{};\n    std::vector<Word> kernel_;\n\
    \n    static AffineXorMap compile(const BinaryExtensionField& f, std::span<const\
    \ Word> a, Word c) {\n        const unsigned b = f.degree();\n        std::vector<Word>\
    \ folded(b), columns(b);\n        // Frobenius^b is the identity. Check each coefficient\
    \ even if it will cancel.\n        for (std::size_t i = 0; i < a.size(); ++i)\
    \ {\n            auto& slot = folded[i % b];\n            slot = f.add(slot, a[i]);\n\
    \        }\n        std::size_t terms = folded.size();\n        while (terms &&\
    \ !folded[terms - 1]) --terms;\n        for (unsigned j = 0; j < b; ++j) {\n \
    \           Word x = Word{1} << j;\n            for (std::size_t i = 0; i < terms;\
    \ ++i) {\n                if (folded[i]) columns[j] ^= f.multiply(folded[i], x);\n\
    \                if (i + 1 < terms) x = f.multiply(x, x);\n            }\n   \
    \     }\n        return AffineXorMap(std::move(columns), c);\n    }\n\npublic:\n\
    \    BinaryFieldAffinePlan(const BinaryExtensionField& field, std::span<const\
    \ Word> a, Word c = 0)\n        : map_(compile(field, a, c)) {\n        for (std::size_t\
    \ i = 0; i < map_.width(); ++i) {\n            Word y = map_.columns()[i], s =\
    \ Word{1} << i;\n            while (y) {\n                const auto p = std::bit_width(y)\
    \ - 1;\n                if (!pivot_[p]) { pivot_[p] = y; source_[p] = s; break;\
    \ }\n                y ^= pivot_[p];\n                s ^= source_[p];\n     \
    \       }\n            if (!y) kernel_.push_back(s); // Bit i is new, so the relations\
    \ are independent.\n        }\n    }\n\n    const AffineXorMap& affine_map() const\
    \ { return map_; }\n    Word apply(Word x) const { return map_.apply(x); }\n \
    \   std::size_t rank() const { return map_.width() - kernel_.size(); }\n    std::span<const\
    \ Word> kernel_basis() const { return kernel_; }\n\n    // All x with L(x)=y are\
    \ one_preimage(y) XOR span(kernel_basis()).\n    std::optional<Word> one_preimage(Word\
    \ y) const {\n        if (map_.width() < 64 && (y >> map_.width()))\n        \
    \    throw std::out_of_range(\"binary affine target outside field\");\n      \
    \  y ^= map_.offset();\n        Word x = 0;\n        while (y) {\n           \
    \ const auto p = std::bit_width(y) - 1;\n            if (!pivot_[p]) return std::nullopt;\n\
    \            y ^= pivot_[p];\n            x ^= source_[p];\n        }\n      \
    \  return x;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/BinaryExtensionField.hpp
  - daily/linear-algebra/AffineXorMap.hpp
  isVerificationFile: false
  path: daily/math/BinaryFieldAffinePlan.hpp
  requiredBy:
  - tests/binary_field_affine_plan.cpp
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/BinaryFieldAffinePlan.hpp
layout: document
title: "\u4E8C\u5143\u62E1\u5927\u4F53\u306E\u7DDA\u5F62\u5316\u591A\u9805\u5F0F\u3068\
  \u9006\u50CF"
---

## 問題

体 \(K=\mathrm{GF}(2^B)\) と係数 \(c,a_0,\dots,a_{m-1}\in K\) が与えられる。
写像

\[
L(x)=c+\sum_{i=0}^{m-1}a_i x^{2^i}
\]

に対し、指定した \(x\) の像、指定した \(y\) の逆像、または \(k\) 回反復した像を求める。
逆像は全列挙せず、**代表解と XOR 基底**で表す。

## API

`eez::daily::BinaryFieldAffinePlan plan(field, a, c = 0)`

- `field` は [BinaryExtensionField](BinaryExtensionField.hpp.html)。元は同じ多項式基底の下位 \(B\) ビットで表す。\(1\le B\le64\)。
- `a[i]` は \(x^{2^i}\) の係数。特に `a[0]` は **定数ではなく \(x\) の係数**。定数項は `c` に渡す。空列なら定数写像。
- `apply(x)` は \(L(x)\)。`rank()` は定数項を除いた線形部分の階数。
- `one_preimage(y)` は \(L(x)=y\) の解を一つ返す。解なしなら `std::nullopt`。解が \(0\) の場合と区別する。
- `kernel_basis()` は線形部分の核の独立な方向を示す読み取り専用ビュー。代表解 \(x_0\) があれば、全解は \(x_0\) と基底ベクトルの任意の部分集合の XOR。個数は \(2^{B-\mathrm{rank}}\) で、64 ビット整数に収まらない場合もある。
- `affine_map()` は [AffineXorMap](../linear-algebra/AffineXorMap.hpp.html) への参照。`power(k)` で写像を \(k\) 回合成する。これは体の元の \(k\) 乗ではない。別の写像と合成する場合は同じビット座標で使う。

係数・定数項が \(B\) ビットからはみ出すと `std::invalid_argument`、`apply`・`one_preimage` の引数がはみ出すと `std::out_of_range`。
plan は必要な表を所有し、構築後に元の体や係数列を保持する必要はない。

## 使用例

\(\mathrm{GF}(8)\) 上で \(x\mapsto x^2+x+1\) の逆像を求める。
\(y=1\) のとき解は \(0,1\) の二つ。

~~~cpp
#include "daily/math/BinaryFieldAffinePlan.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace eez::daily;
    using U = BinaryExtensionField::Word;
    BinaryExtensionField field(3, 0b011); // t^3 + t + 1
    std::array<U, 2> coeff{1, 1};         // x + x^2
    BinaryFieldAffinePlan f(field, coeff, 1);
    auto x = f.one_preimage(1);
    assert(x && f.apply(*x) == 1);
    auto kernel = f.kernel_basis();
    assert(kernel.size() == 1 && kernel[0] == 1);
    assert(f.apply(*x ^ kernel[0]) == 1);
    auto twice = f.affine_map().power(2);
    assert(twice.apply(5) == f.apply(f.apply(5)));
}
~~~

## 仕組みと計算量

\(x\mapsto x^{2^i}\) は \(\mathbb F_2\) 線形で、\(x^{2^B}=x\)。
したがって添字を \(B\) で割った余りごとに係数を XOR し、各基底ベクトルの像から線形写像の列を作れる。
列を XOR 消去し、同じ消去を元の座標にも記録すると、各ピボットの原像と核の基底が得られる。

64 ビットワード演算での上界は次の通り。体は構築済みとする。

| 操作 | 計算量 |
|---|---|
| plan の構築 | \(O(m+B^2\max(1,\min(m,B)))\) |
| 像・代表解を 1 件求める | \(O(B)\) |
| 階数・核のビューを取得 | \(O(1)\) |
| \(k\) 回反復する写像を作る（\(k\ge2\)） | \(O(B^2\log k)\) |

構築後に保持する列・核基底は \(O(B)\) ワード、消去表は長さ 64 の配列 2 本。
