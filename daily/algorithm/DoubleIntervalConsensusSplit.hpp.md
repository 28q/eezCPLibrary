---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_36.cpp
    title: tests/multiset_expansion_36.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_36_samples.cpp
    title: tests/multiset_expansion_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleIntervalConsensusSplit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleIntervalConsensusSplit.hpp
  bundledCode: "#line 2 \"daily/algorithm/DoubleIntervalConsensusSplit.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleIntervalConsensusSplit.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t double_interval_consensus_split(std::vector<std::pair<std::int32_t,\
    \ std::int32_t>> a) {\n    using T = std::pair<std::int32_t, std::int32_t>;\n\
    \    using I = std::int64_t;\n    auto n = a.size();\n    if (n < 2)\n       \
    \ throw std::invalid_argument(\"two nonempty groups\");\n    for (auto [l, r]\
    \ : a)\n        if (l > r)\n            throw std::invalid_argument(\"empty interval\"\
    );\n    std::sort(a.begin(), a.end());\n    auto meet = [](T u, T v) { return\
    \ T{std::max(u.first, v.first), std::min(u.second, v.second)}; };\n    auto len\
    \ = [](T u) { return std::max<I>(0, I(u.second) - u.first + 1); };\n    T all{std::numeric_limits<std::int32_t>::min(),\
    \ std::numeric_limits<std::int32_t>::max()};\n    std::vector<T> s(n + 1, all);\n\
    \    for (auto i = n; i--;)\n        s[i] = meet(a[i], s[i + 1]);\n    T pre =\
    \ all;\n    I best = 0;\n    for (std::size_t i = 0; i < n; ++i) {\n        best\
    \ = std::max(best, len(a[i]) + len(meet(pre, s[i + 1])));\n        if (i)\n  \
    \          best = std::max(best, len(pre) + len(s[i]));\n        pre = meet(pre,\
    \ a[i]);\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleIntervalConsensusSplit.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleIntervalConsensusSplit.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t double_interval_consensus_split(std::vector<std::pair<std::int32_t,\
    \ std::int32_t>> a) {\n    using T = std::pair<std::int32_t, std::int32_t>;\n\
    \    using I = std::int64_t;\n    auto n = a.size();\n    if (n < 2)\n       \
    \ throw std::invalid_argument(\"two nonempty groups\");\n    for (auto [l, r]\
    \ : a)\n        if (l > r)\n            throw std::invalid_argument(\"empty interval\"\
    );\n    std::sort(a.begin(), a.end());\n    auto meet = [](T u, T v) { return\
    \ T{std::max(u.first, v.first), std::min(u.second, v.second)}; };\n    auto len\
    \ = [](T u) { return std::max<I>(0, I(u.second) - u.first + 1); };\n    T all{std::numeric_limits<std::int32_t>::min(),\
    \ std::numeric_limits<std::int32_t>::max()};\n    std::vector<T> s(n + 1, all);\n\
    \    for (auto i = n; i--;)\n        s[i] = meet(a[i], s[i + 1]);\n    T pre =\
    \ all;\n    I best = 0;\n    for (std::size_t i = 0; i < n; ++i) {\n        best\
    \ = std::max(best, len(a[i]) + len(meet(pre, s[i + 1])));\n        if (i)\n  \
    \          best = std::max(best, len(pre) + len(s[i]));\n        pre = meet(pre,\
    \ a[i]);\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DoubleIntervalConsensusSplit.hpp
  requiredBy:
  - tests/multiset_expansion_36.cpp
  - tests/multiset_expansion_36_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoubleIntervalConsensusSplit.hpp
layout: document
title: "\u5168\u533A\u9593\u3092\u4E8C\u7FA4\u306B\u5206\u3051\u3001\u7FA4\u5185\u306E\
  \u5171\u901A\u6574\u6570\u70B9\u6570\u306E\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

閉整数区間が二本以上与えられる。各区間をどちらか一群に入れ、両方を空でないようにする。 二つの共通部分に含まれる整数点数の和の最大値を返す。

## API

`double_interval_consensus_split(intervals)`。32ビット符号付き端点。区間は空でない。

~~~cpp
#include "daily/algorithm/DoubleIntervalConsensusSplit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>>a{ {1,4},{2,5},{3,8} };assert(double_interval_consensus_split(a)==9);
}
~~~

## 正当性と計算量

最大左端と最小右端を取る区間が同群なら、他群を一本だけに縮めてもその一方の共通部分は縮まらない。別群なら、最小右端を持つ群の最大左端以下で始まる区間をその群へ移してよい。これにより左端順での一切れ目になる。他群が空になる場合は singleton の場合に戻せる。よって各一本とその補集合、または各接頭辞と接尾辞を試せばよい。

時間 $O(N\log N)$、空間 $O(N)$。
