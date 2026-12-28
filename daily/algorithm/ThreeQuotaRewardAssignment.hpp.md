---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_35.cpp
    title: tests/multiset_expansion_35.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_35_samples.cpp
    title: tests/multiset_expansion_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeQuotaRewardAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeQuotaRewardAssignment.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeQuotaRewardAssignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeQuotaRewardAssignment.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <queue>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::int64_t three_quota_reward_assignment(std::vector<std::array<std::int32_t,\
    \ 3>> a, unsigned x,\n                                                  unsigned\
    \ y) {\n    using I = std::int64_t;\n    auto n = a.size();\n    if (n > 1000000\
    \ || x > n || y > n - x)\n        throw std::invalid_argument(\"quota\");\n  \
    \  std::sort(a.begin(), a.end(),\n              [](const auto &u, const auto &v)\
    \ { return I(u[0]) - u[1] > I(v[0]) - v[1]; });\n    std::vector<I> pre(n + 1),\
    \ suf(n + 1);\n    I base = 0;\n    for (auto r : a)\n        base += r[2];\n\
    \    for (unsigned t = 0; t < 2; ++t) {\n        std::priority_queue<I, std::vector<I>,\
    \ std::greater<I>> h;\n        I s = 0;\n        auto k = t ? y : x;\n       \
    \ for (std::size_t j = 0; j < n; ++j) {\n            auto i = t ? n - 1 - j :\
    \ j;\n            I g = I(a[i][t]) - a[i][2];\n            s += g;\n         \
    \   h.push(g);\n            if (h.size() > k) {\n                s -= h.top();\n\
    \                h.pop();\n            }\n            if (t)\n               \
    \ suf[i] = s;\n            else\n                pre[i + 1] = s;\n        }\n\
    \    }\n    I best = std::numeric_limits<I>::min();\n    for (std::size_t i =\
    \ x; i <= n - y; ++i)\n        best = std::max(best, pre[i] + suf[i]);\n    return\
    \ base + best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeQuotaRewardAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeQuotaRewardAssignment.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <queue>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::int64_t three_quota_reward_assignment(std::vector<std::array<std::int32_t,\
    \ 3>> a, unsigned x,\n                                                  unsigned\
    \ y) {\n    using I = std::int64_t;\n    auto n = a.size();\n    if (n > 1000000\
    \ || x > n || y > n - x)\n        throw std::invalid_argument(\"quota\");\n  \
    \  std::sort(a.begin(), a.end(),\n              [](const auto &u, const auto &v)\
    \ { return I(u[0]) - u[1] > I(v[0]) - v[1]; });\n    std::vector<I> pre(n + 1),\
    \ suf(n + 1);\n    I base = 0;\n    for (auto r : a)\n        base += r[2];\n\
    \    for (unsigned t = 0; t < 2; ++t) {\n        std::priority_queue<I, std::vector<I>,\
    \ std::greater<I>> h;\n        I s = 0;\n        auto k = t ? y : x;\n       \
    \ for (std::size_t j = 0; j < n; ++j) {\n            auto i = t ? n - 1 - j :\
    \ j;\n            I g = I(a[i][t]) - a[i][2];\n            s += g;\n         \
    \   h.push(g);\n            if (h.size() > k) {\n                s -= h.top();\n\
    \                h.pop();\n            }\n            if (t)\n               \
    \ suf[i] = s;\n            else\n                pre[i + 1] = s;\n        }\n\
    \    }\n    I best = std::numeric_limits<I>::min();\n    for (std::size_t i =\
    \ x; i <= n - y; ++i)\n        best = std::max(best, pre[i] + suf[i]);\n    return\
    \ base + best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeQuotaRewardAssignment.hpp
  requiredBy:
  - tests/multiset_expansion_35.cpp
  - tests/multiset_expansion_35_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeQuotaRewardAssignment.hpp
layout: document
title: "\u4E09\u3064\u306E\u6240\u5C5E\u67A0\u3092\u3061\u3087\u3046\u3069\u6E80\u305F\
  \u3057\u3001\u500B\u4EBA\u5225\u306E\u5831\u916C\u5408\u8A08\u3092\u6700\u5927\u5316\
  \u3059\u308B"
---

各人には三種類の所属に応じて別々の報酬がある。一人を一所属に割り当て、三つの定員を過不足なく満たす。 達成可能な最大報酬を返す。

## API

`three_quota_reward_assignment(rewards,x,y)`。各組は三つの符号付き32ビット報酬、第三枠の人数は残り。$N\le10^6$。

~~~cpp
#include "daily/algorithm/ThreeQuotaRewardAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::int32_t,3>> a{ {5,2,1},{9,8,3},{1,2,7} };assert(three_quota_reward_assignment(a,1,1)==20);
}
~~~

## 正当性と計算量

第一・第二の差が大きい順に並べる。先の人を第二、後の人を第一にしているなら交換して損しない。境界ごとに、第三を基準とした増分の上位 $X$ 個と後方の上位 $Y$ 個をヒープで集計する。

時間 $O(N\log N)$、空間 $O(N)$。
