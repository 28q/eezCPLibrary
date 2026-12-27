---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentRangeTriangles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentRangeTriangles.hpp
  bundledCode: "#line 2 \"daily/algorithm/IndependentRangeTriangles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentRangeTriangles.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::uint64_t independent_range_triangles(std::array<std::pair<int,\
    \ int>, 3> r) {\n    using S = std::int64_t;\n    S total = 1;\n    for (auto\
    \ [l, h] : r) {\n        if (l < 1 || h < l || h > 1000000)\n            throw\
    \ std::invalid_argument(\"invalid positive side interval\");\n        total *=\
    \ h - l + 1;\n    }\n    auto f = [](S t) -> S { return t < 0 ? 0 : (t + 1) *\
    \ (t + 2) * (t + 3) / 6; };\n    for (unsigned i = 0; i < 3; ++i) {\n        auto\
    \ [x, X] = r[(i + 1) % 3];\n        auto [y, Y] = r[(i + 2) % 3];\n        auto\
    \ cum = [&](S z) {\n            z -= x + y;\n            S dx = X - x + 1, dy\
    \ = Y - y + 1;\n            return f(z) - f(z - dx) - f(z - dy) + f(z - dx - dy);\n\
    \        };\n        total -= cum(r[i].second) - cum(r[i].first - 1);\n    }\n\
    \    return static_cast<std::uint64_t>(total);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentRangeTriangles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentRangeTriangles.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::uint64_t independent_range_triangles(std::array<std::pair<int,\
    \ int>, 3> r) {\n    using S = std::int64_t;\n    S total = 1;\n    for (auto\
    \ [l, h] : r) {\n        if (l < 1 || h < l || h > 1000000)\n            throw\
    \ std::invalid_argument(\"invalid positive side interval\");\n        total *=\
    \ h - l + 1;\n    }\n    auto f = [](S t) -> S { return t < 0 ? 0 : (t + 1) *\
    \ (t + 2) * (t + 3) / 6; };\n    for (unsigned i = 0; i < 3; ++i) {\n        auto\
    \ [x, X] = r[(i + 1) % 3];\n        auto [y, Y] = r[(i + 2) % 3];\n        auto\
    \ cum = [&](S z) {\n            z -= x + y;\n            S dx = X - x + 1, dy\
    \ = Y - y + 1;\n            return f(z) - f(z - dx) - f(z - dy) + f(z - dx - dy);\n\
    \        };\n        total -= cum(r[i].second) - cum(r[i].first - 1);\n    }\n\
    \    return static_cast<std::uint64_t>(total);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IndependentRangeTriangles.hpp
  requiredBy:
  - tests/multiset_expansion_22_samples.cpp
  - tests/multiset_expansion_22.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndependentRangeTriangles.hpp
layout: document
title: "\u4E09\u8FBA\u305D\u308C\u305E\u308C\u306E\u6574\u6570\u7BC4\u56F2\u304B\u3089\
  \u6B63\u4E09\u89D2\u4E0D\u7B49\u5F0F\u3092\u6E80\u305F\u3059\u9577\u3055\u306E\u9078\
  \u3073\u65B9\u3092\u6570\u3048\u308B"
---

三つの正整数閉区間を与え、それぞれから辺長を独立に一つずつ選ぶ。区間の重なりや包含を許す。 非退化な三角形となる順序付き選び方の総数を正確に返す。

## API

`independent_range_triangles(bounds)`。各端点は1以上100万以下。三つの箱は区別する。

~~~cpp
#include "daily/algorithm/IndependentRangeTriangles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::pair<int,int>,3> a{std::pair{1,2},std::pair{2,3},std::pair{3,4}}; assert(independent_range_triangles(a)==4);
}
~~~

## 正当性と計算量

全選択から一辺が残り二辺の和以上のものを引く。長さが正なので三つの違反事象は排反。辺を各下限で平行移動し、二変数の和が残る辺以下となる解数を三項の二項係数で累積する。上限を越す二変数は包除で除き、六つの端点だけで計算できる。

時間・空間ともに $O(1)$。
