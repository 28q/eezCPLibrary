---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_09.cpp
    title: tests/sequence_transforms/range_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingSegmentSumMerges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingSegmentSumMerges.hpp
  bundledCode: "#line 2 \"daily/algorithm/NondecreasingSegmentSumMerges.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingSegmentSumMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Merge consecutive positive values\
    \ by addition; retain as many nondecreasing\n// block sums as possible. Returns\
    \ half-open end indices in order.\ninline std::optional<std::vector<std::size_t>>\n\
    nondecreasing_segment_sum_merges(std::span<const int> p, std::size_t budget =\
    \ 4'000'000) {\n    for (int x : p)\n        if (x <= 0)\n            return std::nullopt;\n\
    \    if (p.empty())\n        return std::vector<std::size_t>{};\n    if (p.size()\
    \ >= std::size_t(std::numeric_limits<int>::max()) ||\n        p.size() + 1 > budget\
    \ / (p.size() + 1))\n        throw std::length_error(\"segment sum DP budget\"\
    );\n    const int n = int(p.size()), w = n + 1;\n    std::vector<std::int64_t>\
    \ pref(w), dp(w, -1), next(w, -1);\n    std::vector<int> predecessor(std::size_t(w)\
    \ * w, -1);\n    dp[0] = 0;\n    for (int i = 0; i < n; ++i)\n        pref[i +\
    \ 1] = pref[i] + p[i];\n    int groups = 0;\n    for (int k = 1; k <= n; ++k)\
    \ {\n        std::vector<std::pair<std::int64_t, int>> events;\n        for (int\
    \ j = 0; j < n; ++j)\n            if (dp[j] >= 0)\n                events.emplace_back(pref[j]\
    \ + dp[j], j);\n        if (events.empty())\n            break;\n        std::sort(events.begin(),\
    \ events.end());\n        int best = -1;\n        std::size_t t = 0;\n       \
    \ std::fill(next.begin(), next.end(), -1);\n        for (int i = 1; i <= n; ++i)\
    \ {\n            while (t < events.size() && events[t].first <= pref[i]) {\n \
    \               best = std::max(best, events[t].second);\n                ++t;\n\
    \            }\n            if (best >= 0) {\n                next[i] = pref[i]\
    \ - pref[best];\n                predecessor[std::size_t(k) * w + i] = best;\n\
    \            }\n        }\n        if (next[n] >= 0)\n            groups = k;\n\
    \        dp.swap(next);\n    }\n    std::vector<std::size_t> ends(groups);\n \
    \   int i = n;\n    for (int k = groups; k > 0; --k) {\n        ends[k - 1] =\
    \ std::size_t(i);\n        i = predecessor[std::size_t(k) * w + i];\n    }\n \
    \   return ends;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingSegmentSumMerges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingSegmentSumMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Merge consecutive positive values\
    \ by addition; retain as many nondecreasing\n// block sums as possible. Returns\
    \ half-open end indices in order.\ninline std::optional<std::vector<std::size_t>>\n\
    nondecreasing_segment_sum_merges(std::span<const int> p, std::size_t budget =\
    \ 4'000'000) {\n    for (int x : p)\n        if (x <= 0)\n            return std::nullopt;\n\
    \    if (p.empty())\n        return std::vector<std::size_t>{};\n    if (p.size()\
    \ >= std::size_t(std::numeric_limits<int>::max()) ||\n        p.size() + 1 > budget\
    \ / (p.size() + 1))\n        throw std::length_error(\"segment sum DP budget\"\
    );\n    const int n = int(p.size()), w = n + 1;\n    std::vector<std::int64_t>\
    \ pref(w), dp(w, -1), next(w, -1);\n    std::vector<int> predecessor(std::size_t(w)\
    \ * w, -1);\n    dp[0] = 0;\n    for (int i = 0; i < n; ++i)\n        pref[i +\
    \ 1] = pref[i] + p[i];\n    int groups = 0;\n    for (int k = 1; k <= n; ++k)\
    \ {\n        std::vector<std::pair<std::int64_t, int>> events;\n        for (int\
    \ j = 0; j < n; ++j)\n            if (dp[j] >= 0)\n                events.emplace_back(pref[j]\
    \ + dp[j], j);\n        if (events.empty())\n            break;\n        std::sort(events.begin(),\
    \ events.end());\n        int best = -1;\n        std::size_t t = 0;\n       \
    \ std::fill(next.begin(), next.end(), -1);\n        for (int i = 1; i <= n; ++i)\
    \ {\n            while (t < events.size() && events[t].first <= pref[i]) {\n \
    \               best = std::max(best, events[t].second);\n                ++t;\n\
    \            }\n            if (best >= 0) {\n                next[i] = pref[i]\
    \ - pref[best];\n                predecessor[std::size_t(k) * w + i] = best;\n\
    \            }\n        }\n        if (next[n] >= 0)\n            groups = k;\n\
    \        dp.swap(next);\n    }\n    std::vector<std::size_t> ends(groups);\n \
    \   int i = n;\n    for (int k = groups; k > 0; --k) {\n        ends[k - 1] =\
    \ std::size_t(i);\n        i = predecessor[std::size_t(k) * w + i];\n    }\n \
    \   return ends;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NondecreasingSegmentSumMerges.hpp
  requiredBy:
  - tests/sequence_transforms/range_09.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NondecreasingSegmentSumMerges.hpp
layout: document
title: "\u96A3\u63A5\u8981\u7D20\u3092\u52A0\u7B97\u7D50\u5408\u3057\u3066\u6700\u9577\
  \u306E\u975E\u6E1B\u5C11\u5217\u3092\u6B8B\u3059"
---

正整数列の隣接二要素を和にまとめ、非減少な結果列の要素数を最大にする。 最適な各区間の右端（排他的）。最少結合回数は N−区間数。

## API

`eez::daily::nondecreasing_segment_sum_merges(p,budget)`

P は正に限る。既定 400 万表セルで、超過は std::length_error。非正値は std::nullopt。

**計算量：** $O(N^2\log N)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NondecreasingSegmentSumMerges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{5,2,2};
    auto a=nondecreasing_segment_sum_merges(p);
    assert(a && a->size()==1 && a->front()==3);
}
~~~

## 成立する理由

各結合結果は連続区間の和。すでに k−1 区間になった接頭辞 j ごとに、その最小の最終区間和 d を保持する。次の右端 i に接続できる条件は $S_i\ge S_j+d$。接続可能な j のうち最も右なら、今回の最終和を最小にでき、将来に最も有利である。各層で閾値を並べ替えて走査し、前駆を記録する。
