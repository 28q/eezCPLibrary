---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_binary64_sum.cpp
    title: tests/daily_exact_binary64_sum.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/ExactBinary64Sum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/ExactBinary64Sum.hpp
  bundledCode: "#line 2 \"daily/math/ExactBinary64Sum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExactBinary64Sum.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Exact integer\
    \ sum in units of 2^-1074, rounded just once on value().\nclass ExactBinary64Sum\
    \ {\n    using U=std::uint64_t;\n    using W=std::uint32_t;\n    using Magnitude=std::array<W,68>;\n\
    \    static_assert(sizeof(double)==sizeof(U)&&std::numeric_limits<double>::is_iec559&&\n\
    \                  std::numeric_limits<double>::digits==53&&std::numeric_limits<double>::max_exponent==1024);\n\
    \    static constexpr U sign=U{1}<<63,lead=U{1}<<52,frac=lead-1;\n    Magnitude\
    \ plus_{},minus_{};\n    U size_=0;\n\n    static void add_block(Magnitude& a,std::size_t\
    \ pos,U value) {\n        for (;value;++pos) {\n            const U sum=static_cast<U>(a[pos])+static_cast<W>(value);\n\
    \            a[pos]=static_cast<W>(sum);\n            value=(value>>32)+(sum>>32);\n\
    \        }\n    }\n\n    static void add_array(Magnitude& a,const Magnitude& b)\
    \ {\n        U carry=0;\n        for (std::size_t i=0;i<a.size();++i) {\n    \
    \        const U sum=static_cast<U>(a[i])+b[i]+carry;\n            a[i]=static_cast<W>(sum);\n\
    \            carry=sum>>32;\n        }\n    }\n\npublic:\n    U size() const noexcept\
    \ { return size_; }\n\n    void add(double x) {\n        const U raw=std::bit_cast<U>(x),exp=(raw>>52)&2047;\n\
    \        if (exp==2047) throw std::invalid_argument(\"exact sum needs finite input\"\
    );\n        if (size_==std::numeric_limits<U>::max()) throw std::overflow_error(\"\
    exact sum term count\");\n        ++size_;\n        auto& a=(raw&sign)?minus_:plus_;\n\
    \        const U mantissa=(raw&frac)|(exp?lead:0);\n        const U shift=exp?exp-1:0,off=shift%32,pos=shift/32;\n\
    \        add_block(a,pos,static_cast<U>(static_cast<W>(mantissa))<<off);\n   \
    \     add_block(a,pos+1,(mantissa>>32)<<off);\n    }\n\n    void merge(const ExactBinary64Sum&\
    \ other) {\n        if (other.size_>std::numeric_limits<U>::max()-size_)\n   \
    \         throw std::overflow_error(\"exact sum term count\");\n        size_+=other.size_;\n\
    \        add_array(plus_,other.plus_);\n        add_array(minus_,other.minus_);\n\
    \    }\n\n    double value() const noexcept {\n        auto last=plus_.size();\n\
    \        while (last&&plus_[last-1]==minus_[last-1]) --last;\n        if (!last)\
    \ return 0.0;\n        const bool negative=plus_[last-1]<minus_[last-1];\n   \
    \     const auto& a=negative?minus_:plus_;\n        const auto& b=negative?plus_:minus_;\n\
    \        Magnitude d{};\n        U borrow=0;\n        for (std::size_t i=0;i<last;++i)\
    \ {\n            const U sub=static_cast<U>(b[i])+borrow;\n            d[i]=static_cast<W>(static_cast<U>(a[i])-sub);\n\
    \            borrow=a[i]<sub;\n        }\n        // Borrow cancellation can make\
    \ the top difference limb zero.\n        while (last&&!d[last-1]) --last;\n  \
    \      const U top=32*(last-1)+std::bit_width(d[last-1])-1;\n        const U raw_sign=negative?sign:0;\n\
    \        if (top<=52) return std::bit_cast<double>(raw_sign|(static_cast<U>(d[1])<<32)|d[0]);\n\
    \        const auto bit=[&](U i){return (d[i/32]>>(i%32))&1U;};\n        const\
    \ U drop=top-52;\n        U mantissa=0;\n        for (U k=top+1;k-->drop;) mantissa=(mantissa<<1)|bit(k);\n\
    \        U exponent=top-51;\n        if (bit(drop-1)) {\n            bool sticky=false;\n\
    \            const U lower=drop-1;\n            for (U i=0;i<lower/32;++i) sticky=sticky||d[i]!=0;\n\
    \            const W mask=(W{1}<<(lower%32))-1;\n            sticky=sticky||(d[lower/32]&mask)!=0;\n\
    \            if (sticky||(mantissa&1)) {\n                ++mantissa;\n      \
    \          if (mantissa==2*lead) { mantissa=lead; ++exponent; }\n            }\n\
    \        }\n        if (exponent>=2047) return std::bit_cast<double>(raw_sign|(U{2047}<<52));\n\
    \        return std::bit_cast<double>(raw_sign|(exponent<<52)|(mantissa&frac));\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ExactBinary64Sum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/ExactBinary64Sum.hpp.html\n#include\
    \ <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\n// Exact integer sum in units\
    \ of 2^-1074, rounded just once on value().\nclass ExactBinary64Sum {\n    using\
    \ U=std::uint64_t;\n    using W=std::uint32_t;\n    using Magnitude=std::array<W,68>;\n\
    \    static_assert(sizeof(double)==sizeof(U)&&std::numeric_limits<double>::is_iec559&&\n\
    \                  std::numeric_limits<double>::digits==53&&std::numeric_limits<double>::max_exponent==1024);\n\
    \    static constexpr U sign=U{1}<<63,lead=U{1}<<52,frac=lead-1;\n    Magnitude\
    \ plus_{},minus_{};\n    U size_=0;\n\n    static void add_block(Magnitude& a,std::size_t\
    \ pos,U value) {\n        for (;value;++pos) {\n            const U sum=static_cast<U>(a[pos])+static_cast<W>(value);\n\
    \            a[pos]=static_cast<W>(sum);\n            value=(value>>32)+(sum>>32);\n\
    \        }\n    }\n\n    static void add_array(Magnitude& a,const Magnitude& b)\
    \ {\n        U carry=0;\n        for (std::size_t i=0;i<a.size();++i) {\n    \
    \        const U sum=static_cast<U>(a[i])+b[i]+carry;\n            a[i]=static_cast<W>(sum);\n\
    \            carry=sum>>32;\n        }\n    }\n\npublic:\n    U size() const noexcept\
    \ { return size_; }\n\n    void add(double x) {\n        const U raw=std::bit_cast<U>(x),exp=(raw>>52)&2047;\n\
    \        if (exp==2047) throw std::invalid_argument(\"exact sum needs finite input\"\
    );\n        if (size_==std::numeric_limits<U>::max()) throw std::overflow_error(\"\
    exact sum term count\");\n        ++size_;\n        auto& a=(raw&sign)?minus_:plus_;\n\
    \        const U mantissa=(raw&frac)|(exp?lead:0);\n        const U shift=exp?exp-1:0,off=shift%32,pos=shift/32;\n\
    \        add_block(a,pos,static_cast<U>(static_cast<W>(mantissa))<<off);\n   \
    \     add_block(a,pos+1,(mantissa>>32)<<off);\n    }\n\n    void merge(const ExactBinary64Sum&\
    \ other) {\n        if (other.size_>std::numeric_limits<U>::max()-size_)\n   \
    \         throw std::overflow_error(\"exact sum term count\");\n        size_+=other.size_;\n\
    \        add_array(plus_,other.plus_);\n        add_array(minus_,other.minus_);\n\
    \    }\n\n    double value() const noexcept {\n        auto last=plus_.size();\n\
    \        while (last&&plus_[last-1]==minus_[last-1]) --last;\n        if (!last)\
    \ return 0.0;\n        const bool negative=plus_[last-1]<minus_[last-1];\n   \
    \     const auto& a=negative?minus_:plus_;\n        const auto& b=negative?plus_:minus_;\n\
    \        Magnitude d{};\n        U borrow=0;\n        for (std::size_t i=0;i<last;++i)\
    \ {\n            const U sub=static_cast<U>(b[i])+borrow;\n            d[i]=static_cast<W>(static_cast<U>(a[i])-sub);\n\
    \            borrow=a[i]<sub;\n        }\n        // Borrow cancellation can make\
    \ the top difference limb zero.\n        while (last&&!d[last-1]) --last;\n  \
    \      const U top=32*(last-1)+std::bit_width(d[last-1])-1;\n        const U raw_sign=negative?sign:0;\n\
    \        if (top<=52) return std::bit_cast<double>(raw_sign|(static_cast<U>(d[1])<<32)|d[0]);\n\
    \        const auto bit=[&](U i){return (d[i/32]>>(i%32))&1U;};\n        const\
    \ U drop=top-52;\n        U mantissa=0;\n        for (U k=top+1;k-->drop;) mantissa=(mantissa<<1)|bit(k);\n\
    \        U exponent=top-51;\n        if (bit(drop-1)) {\n            bool sticky=false;\n\
    \            const U lower=drop-1;\n            for (U i=0;i<lower/32;++i) sticky=sticky||d[i]!=0;\n\
    \            const W mask=(W{1}<<(lower%32))-1;\n            sticky=sticky||(d[lower/32]&mask)!=0;\n\
    \            if (sticky||(mantissa&1)) {\n                ++mantissa;\n      \
    \          if (mantissa==2*lead) { mantissa=lead; ++exponent; }\n            }\n\
    \        }\n        if (exponent>=2047) return std::bit_cast<double>(raw_sign|(U{2047}<<52));\n\
    \        return std::bit_cast<double>(raw_sign|(exponent<<52)|(mantissa&frac));\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/ExactBinary64Sum.hpp
  requiredBy:
  - tests/daily_exact_binary64_sum.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/ExactBinary64Sum.hpp
layout: document
title: "binary64 \u306E\u4E38\u3081\u3092\u4E00\u56DE\u306B\u3059\u308B\u6B63\u78BA\
  \u306A\u7DCF\u548C"
---

## 問題

有限の binary64 値が一つずつ与えられる。
それらを実数として足した真の和を、最近接・偶数丸めで一度だけ binary64 に丸めて求める。
入力順や集計の分割によって結果が変わらないことを要求する。

## API

- `ExactBinary64Sum`: 空の集計を作る。IEEE 754 binary64 の値とビット配置を持つ double を使う。
- `add(x)`: 有限 double を追加する。無限大と NaN は std::invalid_argument。
- `merge(other)`: 二つの集計を合算する。元の観測が重複していればその分も数える。
- `size()` / `value()`: 有限入力数と、丸めた和。入力の $+0$ と $-0$ も1件ずつ数える。空の集計や真の和がゼロなら $+0$。
  binary64 への出力だけがオーバーフローする場合は、符号付きの無限大を返す。
  value() が無限大を返した後でも、反対符号の項を追加して相殺できる。

追加・結合で入力数が uint64_t の最大値を超える場合は std::overflow_error。
入力を double に変換する前の丸め誤差は対象外。浮動小数点の丸めモードは変更せず、その設定にかかわらず `value()` は最近接・偶数丸めを返す。

## 計算量

`size()` は件数の参照だけで、加算・結合・丸めは固定長の整数演算。入力数に対し時間・空間ともに \\(O(1)\\)。
高い演算速度よりも順序非依存の正確さを優先する。

各有限値を \\(2^{-1074}\\) の整数倍として分解し、正と負を別々に固定長の整数で保持する。
入力が最大 \\(2^{64}-1\\) 個なので、符号ごとの絶対値の合計は 68 個の 32 ビット語に収まる。
差分の上位 53 ビットと、それより下の丸めビットを調べて結果を構成する。

## 使用例

~~~cpp
#include "daily/math/ExactBinary64Sum.hpp"
#include <cassert>
int main() {
    eez::daily::ExactBinary64Sum a,b;
    a.add(1e300);
    a.add(1.0);
    b.add(-1e300);
    a.merge(b);
    assert(a.value()==1.0);
}
~~~
