---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_25.cpp
    title: tests/multiset_expansion_25.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_25_samples.cpp
    title: tests/multiset_expansion_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OptionalPairDistanceSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptionalPairDistanceSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/OptionalPairDistanceSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OptionalPairDistanceSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> optional_pair_distance_sum(std::span<const\
    \ std::int32_t> a,\n                                                         \
    \      std::size_t k) {\n    if (a.size() > 1000000)\n        throw std::length_error(\"\
    person limit\");\n    if (k > a.size() || (a.size() - k) % 2)\n        return\
    \ std::nullopt;\n    if (k == a.size())\n        return 0;\n    std::vector<std::int32_t>\
    \ p(a.begin(), a.end());\n    std::sort(p.begin(), p.end());\n    using S = std::int64_t;\n\
    \    constexpr S inf = std::numeric_limits<S>::max() / 4;\n    std::vector<S>\
    \ d(k + 1, inf);\n    d[0] = 0;\n    for (std::size_t i = 0; i < p.size(); ++i)\
    \ {\n        for (std::size_t j = std::min(k, i + 1) + 1; j--;) {\n          \
    \  S take = d[j] == inf ? inf : d[j] + ((i - j) % 2 ? S(p[i]) : -S(p[i]));\n \
    \           d[j] = j ? std::min(take, d[j - 1]) : take;\n        }\n    }\n  \
    \  return static_cast<std::uint64_t>(d[k]);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptionalPairDistanceSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OptionalPairDistanceSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> optional_pair_distance_sum(std::span<const\
    \ std::int32_t> a,\n                                                         \
    \      std::size_t k) {\n    if (a.size() > 1000000)\n        throw std::length_error(\"\
    person limit\");\n    if (k > a.size() || (a.size() - k) % 2)\n        return\
    \ std::nullopt;\n    if (k == a.size())\n        return 0;\n    std::vector<std::int32_t>\
    \ p(a.begin(), a.end());\n    std::sort(p.begin(), p.end());\n    using S = std::int64_t;\n\
    \    constexpr S inf = std::numeric_limits<S>::max() / 4;\n    std::vector<S>\
    \ d(k + 1, inf);\n    d[0] = 0;\n    for (std::size_t i = 0; i < p.size(); ++i)\
    \ {\n        for (std::size_t j = std::min(k, i + 1) + 1; j--;) {\n          \
    \  S take = d[j] == inf ? inf : d[j] + ((i - j) % 2 ? S(p[i]) : -S(p[i]));\n \
    \           d[j] = j ? std::min(take, d[j - 1]) : take;\n        }\n    }\n  \
    \  return static_cast<std::uint64_t>(d[k]);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OptionalPairDistanceSum.hpp
  requiredBy:
  - tests/multiset_expansion_25.cpp
  - tests/multiset_expansion_25_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OptionalPairDistanceSum.hpp
layout: document
title: "\u6240\u5B9A\u500B\u6570\u3092\u5916\u3057\u305F\u3042\u3068\u306E\u5168\u54E1\
  \u3092\u7D44\u306B\u3057\u3001\u7D44\u5185\u306E\u5024\u306E\u5DEE\u306E\u7DCF\u548C\
  \u3092\u6700\u5C0F\u306B\u3059\u308B"
---

一次元の整数を持つ人から $K$ 人を自由に除外し、残った全員を二人ずつ組にする。 各組の絶対差の総和の最小値を返す。残人数が負または奇数なら解なし。

## API

`optional_pair_distance_sum(values,omit)`。符号付き32ビット値100万件まで。最大の差を抑えるボトルネック問題ではない。

~~~cpp
#include "daily/algorithm/OptionalPairDistanceSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{0,10,13,30}; assert(optional_pair_distance_sum(a,2)==3);
}
~~~

## 正当性と計算量

選択済みの人は値順に隣どうしを組にすれば最適（交差・包含している組は隣接組へ解き直せる）。整列して左から処理し、除外数別に最小費用を持つ。選ぶ人数が奇数番なら値を引き、偶数番なら値を足すと各対の差になる。あるいは除外して費用不変。

時間 $O(N\log N+N(K+1))$、空間 $O(N+K)$。
