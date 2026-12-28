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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctApprovalBallotEligibility.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctApprovalBallotEligibility.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctApprovalBallotEligibility.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctApprovalBallotEligibility.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<bool> distinct_approval_ballot_eligibility(std::span<const\
    \ std::uint32_t> a,\n                                                        \
    \      std::uint32_t judges, unsigned v,\n                                   \
    \                           unsigned p) {\n    using U = std::uint64_t;\n    std::size_t\
    \ n = a.size();\n    if (n > 1000000 || v > n || p > n)\n        throw std::invalid_argument(\"\
    ballot size or quota\");\n    std::vector<bool> z(n);\n    if (!p)\n        return\
    \ z;\n    std::vector<std::size_t> o(n);\n    std::iota(o.begin(), o.end(), 0);\n\
    \    std::sort(o.begin(), o.end(), [&](auto i, auto j) { return a[i] > a[j]; });\n\
    \    std::vector<U> s(n + 1);\n    for (std::size_t i = 0; i < n; ++i)\n     \
    \   s[i + 1] = s[i] + a[o[i]];\n    for (std::size_t i = 0; i < n; ++i) {\n  \
    \      if (i < p) {\n            z[o[i]] = true;\n            continue;\n    \
    \    }\n        U top = U(a[o[i]]) + (v ? judges : 0);\n        if (top < a[o[p\
    \ - 1]])\n            continue;\n        U cap = U(judges) * (n - i + p - 1) +\
    \ top * (i - p + 1) - (s[i] - s[p - 1]);\n        z[o[i]] = cap >= U(judges) *\
    \ v;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctApprovalBallotEligibility.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctApprovalBallotEligibility.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<bool> distinct_approval_ballot_eligibility(std::span<const\
    \ std::uint32_t> a,\n                                                        \
    \      std::uint32_t judges, unsigned v,\n                                   \
    \                           unsigned p) {\n    using U = std::uint64_t;\n    std::size_t\
    \ n = a.size();\n    if (n > 1000000 || v > n || p > n)\n        throw std::invalid_argument(\"\
    ballot size or quota\");\n    std::vector<bool> z(n);\n    if (!p)\n        return\
    \ z;\n    std::vector<std::size_t> o(n);\n    std::iota(o.begin(), o.end(), 0);\n\
    \    std::sort(o.begin(), o.end(), [&](auto i, auto j) { return a[i] > a[j]; });\n\
    \    std::vector<U> s(n + 1);\n    for (std::size_t i = 0; i < n; ++i)\n     \
    \   s[i + 1] = s[i] + a[o[i]];\n    for (std::size_t i = 0; i < n; ++i) {\n  \
    \      if (i < p) {\n            z[o[i]] = true;\n            continue;\n    \
    \    }\n        U top = U(a[o[i]]) + (v ? judges : 0);\n        if (top < a[o[p\
    \ - 1]])\n            continue;\n        U cap = U(judges) * (n - i + p - 1) +\
    \ top * (i - p + 1) - (s[i] - s[p - 1]);\n        z[o[i]] = cap >= U(judges) *\
    \ v;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctApprovalBallotEligibility.hpp
  requiredBy:
  - tests/multiset_expansion_36.cpp
  - tests/multiset_expansion_36_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctApprovalBallotEligibility.hpp
layout: document
title: "\u5404\u5BE9\u67FB\u54E1\u304C\u7570\u306A\u308B\u5B9A\u6570\u500B\u306B\u52A0\
  \u70B9\u3059\u308B\u3068\u304D\u3001\u5165\u9078\u3067\u304D\u308B\u5019\u88DC\u3092\
  \u5224\u5B9A\u3059\u308B"
---

初期点が与えられ、各審査員がちょうど $V$ 個の相異なる候補へ一点ずつ加える。同点順位は対象の候補に有利に決めてよい。 各候補について、ある投票で上位 $P$ に入れるかを元の順に返す。

## API

`distinct_approval_ballot_eligibility(scores,judges,v,p)`。$0\le V,P\le N\le10^6$。

~~~cpp
#include "daily/algorithm/DistinctApprovalBallotEligibility.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{4,2,2};auto z=distinct_approval_ballot_eligibility(a,1,2,1);assert(z[0]&&!z[1]&&!z[2]);
}
~~~

## 正当性と計算量

候補自身には全票、また元から上位 $P-1$ 個はいくら増えてもよい。それら以外は目標の最終点を超えない範囲で最大限に投票できる。各列容量は審査員数以下なので、必要な票数まで選んで審査員に循環順に割り振れば全員がちょうど $V$ 個になり重複もない。降順の累積和で容量を評価する。

時間 $O(N\log N)$、空間 $O(N)$。
