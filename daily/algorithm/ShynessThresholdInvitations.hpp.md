---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_23.cpp
    title: tests/multiset_expansion_23.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_23_samples.cpp
    title: tests/multiset_expansion_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ShynessThresholdInvitations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShynessThresholdInvitations.hpp
  bundledCode: "#line 2 \"daily/algorithm/ShynessThresholdInvitations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ShynessThresholdInvitations.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    \nnamespace eez::daily {\ninline std::size_t shyness_threshold_invitations(std::span<const\
    \ std::uint64_t> counts) {\n    std::size_t up = 0, added = 0;\n    for (std::size_t\
    \ i = 0; i < counts.size(); ++i)\n        if (counts[i]) {\n            if (up\
    \ < i) {\n                added += i - up;\n                up = i;\n        \
    \    }\n            up += static_cast<std::size_t>(std::min<std::uint64_t>(counts[i],\
    \ counts.size() - up));\n        }\n    return added;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShynessThresholdInvitations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ShynessThresholdInvitations.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    \nnamespace eez::daily {\ninline std::size_t shyness_threshold_invitations(std::span<const\
    \ std::uint64_t> counts) {\n    std::size_t up = 0, added = 0;\n    for (std::size_t\
    \ i = 0; i < counts.size(); ++i)\n        if (counts[i]) {\n            if (up\
    \ < i) {\n                added += i - up;\n                up = i;\n        \
    \    }\n            up += static_cast<std::size_t>(std::min<std::uint64_t>(counts[i],\
    \ counts.size() - up));\n        }\n    return added;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ShynessThresholdInvitations.hpp
  requiredBy:
  - tests/multiset_expansion_23.cpp
  - tests/multiset_expansion_23_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ShynessThresholdInvitations.hpp
layout: document
title: "\u65E2\u306B\u7ACB\u3063\u305F\u4EBA\u6570\u304C\u95BE\u5024\u306B\u9054\u3059\
  \u308B\u3068\u7ACB\u3064\u89B3\u5BA2\u3092\u5168\u54E1\u7ACB\u305F\u305B\u308B\u6700\
  \u5C11\u306E\u62DB\u5F85\u4EBA\u6570\u3092\u6C42\u3081\u308B"
---

閾値 $i$ の観客は、既に立った人が $i$ 人以上になった時だけ立つ。各閾値の人数が与えられ、常に最初から立てる補助客を追加できる。 全観客が立つために必要な補助客の最少人数を返す。

## API

`shyness_threshold_invitations(counts)`。ゼロ人数の末尾レベルに届かせる必要はない。

~~~cpp
#include "daily/algorithm/ShynessThresholdInvitations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{0,2,0,3}; assert(shyness_threshold_invitations(a)==1);
}
~~~

## 正当性と計算量

閾値を小さい順に処理する。人数が正のレベルで先に立った元観客と招待客の合計が閾値に足りなければ、その不足分は後の誰も補えないので追加が必須。ちょうどその分だけ追加すれば今の全員が立つ。累積を列長で飽和させ件数和オーバーフローを避ける。

時間 $O(K)$、空間 $O(1)$。
