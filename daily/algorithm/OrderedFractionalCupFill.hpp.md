---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_28.cpp
    title: tests/multiset_expansion_28.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_28_samples.cpp
    title: tests/multiset_expansion_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedFractionalCupFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedFractionalCupFill.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedFractionalCupFill.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedFractionalCupFill.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::uint32_t>>\nordered_fractional_cup_fill(std::span<const\
    \ std::uint32_t> cap, std::uint64_t total, std::uint32_t p = 1,\n            \
    \                std::uint32_t q = 2) {\n    using U = std::uint64_t;\n    if\
    \ (!q || p > q)\n        throw std::invalid_argument(\"fill fraction\");\n   \
    \ if (cap.size() > 1000000)\n        throw std::length_error(\"cups\");\n    std::vector<std::uint32_t>\
    \ z(cap.size());\n    std::vector<std::size_t> ids(cap.size());\n    U amount\
    \ = 0, space = 0;\n    for (std::size_t i = 0; i < cap.size(); ++i) {\n      \
    \  auto prod = U(cap[i]) * p;\n        z[i] = static_cast<std::uint32_t>(prod\
    \ / q + (prod % q != 0));\n        amount += z[i];\n        space += cap[i];\n\
    \        ids[i] = i;\n    }\n    if (total < amount || total > space)\n      \
    \  return std::nullopt;\n    std::sort(ids.begin(), ids.end(), [&](auto i, auto\
    \ j) { return cap[i] > cap[j]; });\n    auto left = total - amount;\n    for (auto\
    \ i : ids) {\n        auto x = std::min<U>(left, cap[i] - z[i]);\n        z[i]\
    \ += static_cast<std::uint32_t>(x);\n        left -= x;\n    }\n    return z;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedFractionalCupFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedFractionalCupFill.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::uint32_t>>\nordered_fractional_cup_fill(std::span<const\
    \ std::uint32_t> cap, std::uint64_t total, std::uint32_t p = 1,\n            \
    \                std::uint32_t q = 2) {\n    using U = std::uint64_t;\n    if\
    \ (!q || p > q)\n        throw std::invalid_argument(\"fill fraction\");\n   \
    \ if (cap.size() > 1000000)\n        throw std::length_error(\"cups\");\n    std::vector<std::uint32_t>\
    \ z(cap.size());\n    std::vector<std::size_t> ids(cap.size());\n    U amount\
    \ = 0, space = 0;\n    for (std::size_t i = 0; i < cap.size(); ++i) {\n      \
    \  auto prod = U(cap[i]) * p;\n        z[i] = static_cast<std::uint32_t>(prod\
    \ / q + (prod % q != 0));\n        amount += z[i];\n        space += cap[i];\n\
    \        ids[i] = i;\n    }\n    if (total < amount || total > space)\n      \
    \  return std::nullopt;\n    std::sort(ids.begin(), ids.end(), [&](auto i, auto\
    \ j) { return cap[i] > cap[j]; });\n    auto left = total - amount;\n    for (auto\
    \ i : ids) {\n        auto x = std::min<U>(left, cap[i] - z[i]);\n        z[i]\
    \ += static_cast<std::uint32_t>(x);\n        left -= x;\n    }\n    return z;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedFractionalCupFill.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedFractionalCupFill.hpp
layout: document
title: "\u5BB9\u91CF\u306E\u6C7A\u307E\u3063\u305F\u5404\u5BB9\u5668\u3092\u540C\u3058\
  \u6BD4\u7387\u4EE5\u4E0A\u6E80\u305F\u3057\u3001\u5927\u304D\u3044\u5BB9\u5668\u306E\
  \u5272\u5F53\u304C\u5C11\u306A\u304F\u306A\u3089\u306A\u3044\u3088\u3046\u306B\u914D\
  \u308B"
---

容器の容量、総量、共通の最低充填率 $p/q$ が与えられる。整数量を配り、容量が厳密に大きい容器には、小さい容器以上の量を入れる。 全量を分配する割当を返す。条件を満たさなければ解なし。

## API

`ordered_fractional_cup_fill(cap,total,p=1,q=2)`。容量・分子・分母は32ビット非負、$0\le p\le q$ かつ $q>0$。件数100万以下。

~~~cpp
#include "daily/algorithm/OrderedFractionalCupFill.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{8,7};auto z=ordered_fractional_cup_fill(a,10);assert(z && (*z)[0]+(*z)[1]==10 && (*z)[0]>=(*z)[1]);
}
~~~

## 正当性と計算量

各容器に最低量の切り上げを置く。この時点で容量順は保たれる。余りを容量降順に満杯になるまで入れると、それまでに増やした大容器は小容器より少なくならず、まだ増やしていない小容器は最低量のまま。

時間 $O(N\log N)$、空間 $O(N)$。
