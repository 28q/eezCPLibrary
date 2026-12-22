---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/BinaryFieldAffinePlan.hpp
    title: "\u4E8C\u5143\u62E1\u5927\u4F53\u306E\u7DDA\u5F62\u5316\u591A\u9805\u5F0F\
      \u3068\u9006\u50CF"
  - icon: ':warning:'
    path: daily/math/FieldExtension.hpp
    title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FB\
      k \u4E57\u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
  - icon: ':warning:'
    path: tests/binary_field_affine_plan.cpp
    title: tests/binary_field_affine_plan.cpp
  - icon: ':warning:'
    path: tests/daily_dyadic_field_and_cover.cpp
    title: tests/daily_dyadic_field_and_cover.cpp
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BinaryExtensionField.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinaryExtensionField.hpp
  bundledCode: "#line 2 \"daily/math/BinaryExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BinaryExtensionField.hpp.html\n\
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
    }  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinaryExtensionField.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BinaryExtensionField.hpp.html\n\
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
    }  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/BinaryExtensionField.hpp
  requiredBy:
  - daily/math/FieldExtension.hpp
  - daily/math/BinaryFieldAffinePlan.hpp
  - tests/daily_dyadic_field_and_cover.cpp
  - tests/binary_field_affine_plan.cpp
  - tests/unified_field_extension.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/BinaryExtensionField.hpp
layout: document
title: "\u4E8C\u5143\u62E1\u5927\u4F53\u306E\u6F14\u7B97\u3068\u4E8C\u6B21\u65B9\u7A0B\
  \u5F0F"
---

## 問題

次数 \(B\) のモニックな二元多項式が与えられる。既約か確認し、その多項式で定義される体 \(\mathrm{GF}(2^B)\) 上で演算する。

## API

`BinaryExtensionField(degree,lower), add, multiply, power, inverse, trace, solve_artin_schreier`

\(1\le B\le64\)。法の最上位項 \(x^B\) を除いた係数を `lower` として渡す。係数 \(x^i\) がビット \(i\)。
法は \(x^B+\sum_{i<B}(\texttt{lower のビット }i)x^i\) として解釈する。次数が範囲外・法が既約でない・`lower` の上位ビットが立つ場合は `std::invalid_argument`。入力の元も同じく下位 \(B\) ビットで表し、上位ビットが立つ表現は `std::invalid_argument`（自動還元しない）。\(B=64\) は全64ビットを使う。
`degree()` は次数。`add` は XOR。`power(a,e)` の指数は符号なし64ビットで、0乗は1。`inverse(0)` は `std::domain_error`。`trace(a)` は 0 または 1。`solve_artin_schreier(a)` は \(z^2+z=a\) の解を一つ返し、なければ `std::nullopt`。可解条件は `trace(a)==0` で、もう一つの解は \(z+1\)（ビット表現で `z ^ 1`）。
これは入力多項式で決める座標表示であり、nim 積のビット表現とは一般に一致しない。

## 計算量

64ビットワード演算で、構築・逆元・トレース \(O(B^2)\)、加算 \(O(1)\)、乗算・二次式照会 \(O(B)\)。累乗は \(e\ge2\) で \(O(B\log e)\)、指数0は定数時間。保持する二次式の消去表は長さ64の2配列。

## 使用例

~~~cpp
#include "daily/math/BinaryExtensionField.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::BinaryExtensionField f(8,0x1b);
    assert(f.multiply(0x57,0x83)==0xc1);
    assert(f.multiply(0x57,f.inverse(0x57))==1);
}
~~~
