---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_berlekamp_massey.cpp
    title: tests/daily_berlekamp_massey.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-other/yosupo-find-linear-recurrence.test.cpp
    title: verify/verify-yosupo-other/yosupo-find-linear-recurrence.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/BerlekampMassey.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BerlekampMassey.hpp
  bundledCode: "#line 2 \"daily/dp/BerlekampMassey.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/BerlekampMassey.hpp.html\n\
    \n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// The current coefficients fit precisely the prefix\
    \ seen so far.\ntemplate<class T>\nclass BerlekampMassey {\n    std::vector<T>\
    \ seen_;\n    std::vector<T> relation_{T(1)}, previous_{T(1)};\n    T inverse_discrepancy_\
    \ = T(1);\n    std::size_t ncoeff_ = 0, shift_ = 1;\n\npublic:\n    std::size_t\
    \ size() const { return seen_.size(); }\n    std::size_t order() const { return\
    \ ncoeff_; }\n\n    std::size_t push(T value) {\n        const auto i = size();\n\
    \        T discrepancy = value;\n        for (std::size_t j = 1; j <= ncoeff_;\
    \ ++j)\n            discrepancy = discrepancy + relation_[j] * seen_[i - j];\n\
    \        seen_.push_back(std::move(value));\n        if (discrepancy == T{}) {\n\
    \            ++shift_;\n            return order();\n        }\n        if (shift_\
    \ > relation_.max_size() - previous_.size())\n            throw std::length_error(\"\
    recurrence relation too large\");\n        const bool raises_order = ncoeff_ <=\
    \ i / 2;\n        std::vector<T> backup;\n        if (raises_order) backup = relation_;\n\
    \        if (relation_.size() < previous_.size() + shift_)\n            relation_.resize(previous_.size()\
    \ + shift_, T{});\n        const T scale = discrepancy * inverse_discrepancy_;\n\
    \        for (std::size_t j = 0; j < previous_.size(); ++j)\n            relation_[j\
    \ + shift_] = relation_[j + shift_] - previous_[j] * scale;\n        if (raises_order)\
    \ {\n            ncoeff_ = i + 1 - ncoeff_;\n            previous_ = std::move(backup);\n\
    \            if constexpr (requires { discrepancy.inv(); })\n                inverse_discrepancy_\
    \ = discrepancy.inv();\n            else inverse_discrepancy_ = T(1) / discrepancy;\n\
    \            shift_ = 1;\n        } else {\n            ++shift_;\n        }\n\
    \        return order();\n    }\n\n    // Oldest coefficient first: a[i] = sum(c[j]\
    \ * a[i-order()+j]).\n    std::vector<T> coefficients() const {\n        std::vector<T>\
    \ out;\n        out.reserve(ncoeff_);\n        for (std::size_t j = ncoeff_; j\
    \ > 0; --j) out.push_back(T{} - relation_[j]);\n        return out;\n    }\n};\n\
    \n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BerlekampMassey.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/BerlekampMassey.hpp.html\n\n#include\
    \ <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// The current coefficients fit precisely the prefix seen so\
    \ far.\ntemplate<class T>\nclass BerlekampMassey {\n    std::vector<T> seen_;\n\
    \    std::vector<T> relation_{T(1)}, previous_{T(1)};\n    T inverse_discrepancy_\
    \ = T(1);\n    std::size_t ncoeff_ = 0, shift_ = 1;\n\npublic:\n    std::size_t\
    \ size() const { return seen_.size(); }\n    std::size_t order() const { return\
    \ ncoeff_; }\n\n    std::size_t push(T value) {\n        const auto i = size();\n\
    \        T discrepancy = value;\n        for (std::size_t j = 1; j <= ncoeff_;\
    \ ++j)\n            discrepancy = discrepancy + relation_[j] * seen_[i - j];\n\
    \        seen_.push_back(std::move(value));\n        if (discrepancy == T{}) {\n\
    \            ++shift_;\n            return order();\n        }\n        if (shift_\
    \ > relation_.max_size() - previous_.size())\n            throw std::length_error(\"\
    recurrence relation too large\");\n        const bool raises_order = ncoeff_ <=\
    \ i / 2;\n        std::vector<T> backup;\n        if (raises_order) backup = relation_;\n\
    \        if (relation_.size() < previous_.size() + shift_)\n            relation_.resize(previous_.size()\
    \ + shift_, T{});\n        const T scale = discrepancy * inverse_discrepancy_;\n\
    \        for (std::size_t j = 0; j < previous_.size(); ++j)\n            relation_[j\
    \ + shift_] = relation_[j + shift_] - previous_[j] * scale;\n        if (raises_order)\
    \ {\n            ncoeff_ = i + 1 - ncoeff_;\n            previous_ = std::move(backup);\n\
    \            if constexpr (requires { discrepancy.inv(); })\n                inverse_discrepancy_\
    \ = discrepancy.inv();\n            else inverse_discrepancy_ = T(1) / discrepancy;\n\
    \            shift_ = 1;\n        } else {\n            ++shift_;\n        }\n\
    \        return order();\n    }\n\n    // Oldest coefficient first: a[i] = sum(c[j]\
    \ * a[i-order()+j]).\n    std::vector<T> coefficients() const {\n        std::vector<T>\
    \ out;\n        out.reserve(ncoeff_);\n        for (std::size_t j = ncoeff_; j\
    \ > 0; --j) out.push_back(T{} - relation_[j]);\n        return out;\n    }\n};\n\
    \n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/BerlekampMassey.hpp
  requiredBy:
  - tests/daily_berlekamp_massey.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-other/yosupo-find-linear-recurrence.test.cpp
documentation_of: daily/dp/BerlekampMassey.hpp
layout: document
title: "\u9010\u6B21 Berlekamp\u2013Massey\u30FB\u6700\u77ED\u7DDA\u5F62\u6F38\u5316\
  \u5F0F"
---

体の要素列に値を1個ずつ追加し、現在の接頭辞と整合する最短の線形漸化式を求める。
有限の接頭辞に整合する式であり、未知の続きを予測できるとは限らない。同じ最小次数の式が複数あれば、そのうちの一つを返す。

## API

- `BerlekampMassey<T>()`：空列から始める。体の要素型を渡す。`T{}` が零元、`T(1)` が単位元で、厳密な加減乗算・零判定を要する。非零値の逆元は `inv()`（利用できなければ `T(1)/x`）で求める。
- `push(a)`：値を一つ追加して、最新の最小次数を返す。`size()` は観測数、`order()` は最小次数。
- `coefficients()`：次数 $D$ の係数を、最も古い項の係数から新しい項の係数の順に並べた長さ $D$ の `std::vector<T>` として返す。
  観測列の範囲で $i\ge D$ のとき $a_i=\sum_{j=0}^{D-1}c_j a_{i-D+j}$。
- 空列・全て零の列の次数は $0$。先頭が零の係数列でも、長さ $D$ を切り詰めてはいけない。次数0を `LinearRecurrence` に渡すことはできない。

## 計算量

追加後の次数を $D$ として、追加1回の処理時間は償却 $O(D)$（$D>0$、体演算を定数時間とした場合）。次数が0のままの追加は定数時間（償却）。次数が増えるときだけ逆元を1回計算する。
係数の取得は $O(D)$、観測数 $N$ で記憶領域は $O(N)$。

~~~cpp
#include <cassert>
#include "daily/dp/BerlekampMassey.hpp"
#include "daily/convolution/ntt998.hpp"
int main() {
    using M = eez::daily::ntt998::mint;
    eez::daily::BerlekampMassey<M> bm;
    for (int x : {0,1,1,2,3,5,8}) bm.push(x);
    assert(bm.order() == 2 && (bm.coefficients() == std::vector<M>{1,1}));
}
~~~
