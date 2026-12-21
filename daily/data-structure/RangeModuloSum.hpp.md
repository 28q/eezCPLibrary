---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_distinct_modulo_snapshots.cpp
    title: tests/daily_distinct_modulo_snapshots.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModuloSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeModuloSum.hpp
  bundledCode: "#line 2 \"daily/data-structure/RangeModuloSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModuloSum.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Nonnegative unsigned cells and\
    \ positive divisors. Sum is computed\n// in the chosen unsigned accumulator's\
    \ modular arithmetic.\ntemplate<std::unsigned_integral UInt=std::uint64_t,std::unsigned_integral\
    \ Sum=std::uint64_t>\nrequires (!std::same_as<UInt,bool> && !std::same_as<Sum,bool>\
    \ &&\n          std::numeric_limits<Sum>::digits>=std::numeric_limits<UInt>::digits)\n\
    class RangeModuloSum {\n    struct Node { UInt max{}; Sum sum{}; };\n    std::size_t\
    \ n_,base_=1;\n    std::vector<Node> tree_;\n    void pull(std::size_t p) {\n\
    \        const auto& a=tree_[p*2]; const auto& b=tree_[p*2+1];\n        tree_[p]={std::max(a.max,b.max),static_cast<Sum>(a.sum+b.sum)};\n\
    \    }\n    void reduce(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,UInt d) {\n        if (r<=a || b<=l || tree_[p].max<d) return;\n\
    \        if (b-a==1) {\n            auto v=static_cast<UInt>(tree_[p].max%d);\n\
    \            tree_[p]={v,v};\n            return;\n        }\n        auto m=(a+b)/2;\n\
    \        reduce(p*2,a,m,l,r,d);\n        reduce(p*2+1,m,b,l,r,d);\n        pull(p);\n\
    \    }\n    void check(std::size_t l,std::size_t r) const {\n        if (l>r ||\
    \ r>n_) throw std::out_of_range(\"RangeModuloSum range\");\n    }\npublic:\n \
    \   explicit RangeModuloSum(std::span<const UInt> a):n_(a.size()) {\n        while\
    \ (base_<n_) {\n            if (base_>std::numeric_limits<std::size_t>::max()/2)\n\
    \                throw std::length_error(\"RangeModuloSum capacity\");\n     \
    \       base_*=2;\n        }\n        if (base_>tree_.max_size()/2) throw std::length_error(\"\
    RangeModuloSum capacity\");\n        tree_.resize(base_*2);\n        for (std::size_t\
    \ i=0;i<n_;++i) tree_[base_+i]={a[i],a[i]};\n        for (auto i=base_;--i;) pull(i);\n\
    \    }\n    void set(std::size_t i,UInt v) {\n        if (i>=n_) throw std::out_of_range(\"\
    RangeModuloSum index\");\n        auto p=base_+i;\n        tree_[p]={v,v};\n \
    \       while ((p/=2)!=0) pull(p);\n    }\n    void modulo(std::size_t l,std::size_t\
    \ r,UInt d) {\n        check(l,r);\n        if (!d) throw std::invalid_argument(\"\
    RangeModuloSum divisor\");\n        if (l<r) reduce(1,0,base_,l,r,d);\n    }\n\
    \    Sum sum(std::size_t l,std::size_t r) const {\n        check(l,r);\n     \
    \   Sum result=0;\n        for (l+=base_,r+=base_;l<r;l/=2,r/=2) {\n         \
    \   if (l%2) result+=tree_[l++].sum;\n            if (r%2) result+=tree_[--r].sum;\n\
    \        }\n        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeModuloSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModuloSum.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Nonnegative unsigned cells and\
    \ positive divisors. Sum is computed\n// in the chosen unsigned accumulator's\
    \ modular arithmetic.\ntemplate<std::unsigned_integral UInt=std::uint64_t,std::unsigned_integral\
    \ Sum=std::uint64_t>\nrequires (!std::same_as<UInt,bool> && !std::same_as<Sum,bool>\
    \ &&\n          std::numeric_limits<Sum>::digits>=std::numeric_limits<UInt>::digits)\n\
    class RangeModuloSum {\n    struct Node { UInt max{}; Sum sum{}; };\n    std::size_t\
    \ n_,base_=1;\n    std::vector<Node> tree_;\n    void pull(std::size_t p) {\n\
    \        const auto& a=tree_[p*2]; const auto& b=tree_[p*2+1];\n        tree_[p]={std::max(a.max,b.max),static_cast<Sum>(a.sum+b.sum)};\n\
    \    }\n    void reduce(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,UInt d) {\n        if (r<=a || b<=l || tree_[p].max<d) return;\n\
    \        if (b-a==1) {\n            auto v=static_cast<UInt>(tree_[p].max%d);\n\
    \            tree_[p]={v,v};\n            return;\n        }\n        auto m=(a+b)/2;\n\
    \        reduce(p*2,a,m,l,r,d);\n        reduce(p*2+1,m,b,l,r,d);\n        pull(p);\n\
    \    }\n    void check(std::size_t l,std::size_t r) const {\n        if (l>r ||\
    \ r>n_) throw std::out_of_range(\"RangeModuloSum range\");\n    }\npublic:\n \
    \   explicit RangeModuloSum(std::span<const UInt> a):n_(a.size()) {\n        while\
    \ (base_<n_) {\n            if (base_>std::numeric_limits<std::size_t>::max()/2)\n\
    \                throw std::length_error(\"RangeModuloSum capacity\");\n     \
    \       base_*=2;\n        }\n        if (base_>tree_.max_size()/2) throw std::length_error(\"\
    RangeModuloSum capacity\");\n        tree_.resize(base_*2);\n        for (std::size_t\
    \ i=0;i<n_;++i) tree_[base_+i]={a[i],a[i]};\n        for (auto i=base_;--i;) pull(i);\n\
    \    }\n    void set(std::size_t i,UInt v) {\n        if (i>=n_) throw std::out_of_range(\"\
    RangeModuloSum index\");\n        auto p=base_+i;\n        tree_[p]={v,v};\n \
    \       while ((p/=2)!=0) pull(p);\n    }\n    void modulo(std::size_t l,std::size_t\
    \ r,UInt d) {\n        check(l,r);\n        if (!d) throw std::invalid_argument(\"\
    RangeModuloSum divisor\");\n        if (l<r) reduce(1,0,base_,l,r,d);\n    }\n\
    \    Sum sum(std::size_t l,std::size_t r) const {\n        check(l,r);\n     \
    \   Sum result=0;\n        for (l+=base_,r+=base_;l<r;l/=2,r/=2) {\n         \
    \   if (l%2) result+=tree_[l++].sum;\n            if (r%2) result+=tree_[--r].sum;\n\
    \        }\n        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RangeModuloSum.hpp
  requiredBy:
  - tests/daily_distinct_modulo_snapshots.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RangeModuloSum.hpp
layout: document
title: "\u533A\u9593\u5270\u4F59\u66F4\u65B0\u3068\u533A\u9593\u548C"
---

非負整数列に対して、点代入と
区間 $[l,r)$ 内の各値を $a_i\bmod m$ に置き換える更新が与えられる。
各照会時点での区間和を求める。

## API

- `RangeModuloSum<UInt,Sum>(a)`：`span<const UInt>` から構築します。
  `UInt` と `Sum` は `bool` 以外の符号なし整数型で、`Sum` のビット幅は `UInt` 以上。既定値は両方 `uint64_t`。
- `set(i,x)`：位置 $i$ の値を $x$ にする。
- `modulo(l,r,m)`：正の整数 $m$ で各値の剰余を取ります。$m=0$ は空区間でも例外です。
- `sum(l,r)`：区間和。空区間は $0$。結果は `Sum` のビット幅 $w$ に対して $2^w$ を法とする剰余です。正確な和が必要なら結果が型に収まる範囲で使う。

添字は $0$ 始まり。範囲外の点・逆転や範囲外の半開区間は `std::out_of_range`。
要素が非負の場合のみ。各値を上限で切る `chmin` とは異なる。
区間の最大値が $m$ より小さければ、その区間ではすべての要素が変わらない。

## 計算量

構築と領域 $O(N)$。$L=1+\log(N+1)$ とすると、点代入・区間和 $O(L)$。空区間の操作は定数時間。
剰余更新で実際に変わる要素が $K$ 個なら $O((K+1)L)$。
実際に変わるときは、その値は半分未満に減るため、初期値と代入値を合わせたビット長の総和を $B$ とすると、
$Q$ 操作の合計は構築を除いて $O((Q+B)L)$。
