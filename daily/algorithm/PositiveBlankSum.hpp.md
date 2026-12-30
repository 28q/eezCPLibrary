---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PositiveBlankSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PositiveBlankSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/PositiveBlankSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PositiveBlankSum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> minimum_positive_blank_sum(std::span<const\
    \ std::uint32_t> a,std::span<const std::uint32_t> b){\n    auto bounds=[](std::span<const\
    \ std::uint32_t> x){\n        if(x.size()>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many cells\");\n        std::uint64_t sum=0;bool\
    \ free=false;\n        for(auto t:x){free|=t==0;sum+=t?t:1;}return std::pair{sum,free};\n\
    \    };\n    auto [u,fu]=bounds(a);auto [v,fv]=bounds(b);\n    if((u<v&&!fu)||(v<u&&!fv))return\
    \ std::nullopt;\n    return std::max(u,v);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PositiveBlankSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PositiveBlankSum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> minimum_positive_blank_sum(std::span<const\
    \ std::uint32_t> a,std::span<const std::uint32_t> b){\n    auto bounds=[](std::span<const\
    \ std::uint32_t> x){\n        if(x.size()>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many cells\");\n        std::uint64_t sum=0;bool\
    \ free=false;\n        for(auto t:x){free|=t==0;sum+=t?t:1;}return std::pair{sum,free};\n\
    \    };\n    auto [u,fu]=bounds(a);auto [v,fv]=bounds(b);\n    if((u<v&&!fu)||(v<u&&!fv))return\
    \ std::nullopt;\n    return std::max(u,v);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PositiveBlankSum.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PositiveBlankSum.hpp
layout: document
title: "\u4E8C\u5217\u306E 0 \u3092\u6B63\u6574\u6570\u306B\u7F6E\u63DB\u3057\u3066\
  \u7DCF\u548C\u3092\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u5024"
---

0 は空欄、他の正整数は変更不可とする。各袋の空欄すべてを個別に任意の正整数に置き換える。 両袋で一致させられる最小の総和を求める。

## API

`minimum_positive_blank_sum(a,b)` は最小共通総和または `nullopt`。非負32ビット要素、各袋の長さは32ビット範囲。充填値は正整数で、入力型の最大値には制限しない。

~~~cpp
#include "daily/algorithm/PositiveBlankSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{0,2},b{5};
    assert(minimum_positive_blank_sum(a,b)==5);
}
~~~

## 正当性と計算量

空欄を 1 にした総和が最小値。空欄が一つ以上あればその一つの値だけ増やして、それ以上の任意の総和にできる。二つの可達範囲の共通部分の最小を返す。

両袋の合計個数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。
