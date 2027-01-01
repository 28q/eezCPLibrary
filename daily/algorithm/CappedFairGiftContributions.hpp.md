---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_41.cpp
    title: tests/multiset_expansion_41.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_41_samples.cpp
    title: tests/multiset_expansion_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CappedFairGiftContributions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedFairGiftContributions.hpp
  bundledCode: "#line 2 \"daily/algorithm/CappedFairGiftContributions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedFairGiftContributions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::uint32_t>>\ncapped_fair_gift_contributions(std::span<const\
    \ std::uint32_t> cap, std::uint64_t total) {\n  std::vector<std::size_t> order(cap.size());\n\
    \  std::iota(order.begin(), order.end(), std::size_t{0});\n  std::sort(order.begin(),\
    \ order.end(),\n            [&](auto i, auto j) { return cap[i] != cap[j] ? cap[i]\
    \ > cap[j] : i < j; });\n  std::vector<std::uint32_t> out(cap.size());\n  auto\
    \ left = total;\n  for (auto n = cap.size(); n; --n) {\n    auto i = order[n -\
    \ 1];\n    if (left / n >= cap[i]) {\n      out[i] = cap[i];\n      left -= cap[i];\n\
    \      continue;\n    }\n    for (std::size_t j = 0; j < n; ++j) {\n      out[order[j]]\
    \ = static_cast<std::uint32_t>(left / n + (j < left % n));\n    }\n    left =\
    \ 0;\n    break;\n  }\n  if (left) {\n    return std::nullopt;\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedFairGiftContributions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CappedFairGiftContributions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::uint32_t>>\ncapped_fair_gift_contributions(std::span<const\
    \ std::uint32_t> cap, std::uint64_t total) {\n  std::vector<std::size_t> order(cap.size());\n\
    \  std::iota(order.begin(), order.end(), std::size_t{0});\n  std::sort(order.begin(),\
    \ order.end(),\n            [&](auto i, auto j) { return cap[i] != cap[j] ? cap[i]\
    \ > cap[j] : i < j; });\n  std::vector<std::uint32_t> out(cap.size());\n  auto\
    \ left = total;\n  for (auto n = cap.size(); n; --n) {\n    auto i = order[n -\
    \ 1];\n    if (left / n >= cap[i]) {\n      out[i] = cap[i];\n      left -= cap[i];\n\
    \      continue;\n    }\n    for (std::size_t j = 0; j < n; ++j) {\n      out[order[j]]\
    \ = static_cast<std::uint32_t>(left / n + (j < left % n));\n    }\n    left =\
    \ 0;\n    break;\n  }\n  if (left) {\n    return std::nullopt;\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CappedFairGiftContributions.hpp
  requiredBy:
  - tests/multiset_expansion_41.cpp
  - tests/multiset_expansion_41_samples.cpp
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CappedFairGiftContributions.hpp
layout: document
title: "\u500B\u5225\u4E0A\u9650\u4ED8\u304D\u6574\u6570\u914D\u5206\u3067\u5E73\u5747\
  \u304B\u3089\u306E\u504F\u5DEE\u3092\u8F9E\u66F8\u9806\u6700\u5C0F\u5316"
---

各人の支払上限と合計費用に対し、平均からの距離を大きい順に辞書順最小化する。 上限の大きい人、同額なら入力順を端数優先とした支払い内訳。足りなければ不可能を返す。

## API

<code>capped_fair_gift_contributions(cap,total)</code>。上限は非負32ビット。実現不能なら空の optional。

~~~cpp
#include "daily/algorithm/CappedFairGiftContributions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{1,4,4}; auto z=capped_fair_gift_contributions(c,6); assert(z && (*z==std::vector<std::uint32_t>{1,3,2}));
}
~~~

## 正当性と計算量

低い支払額を1増やして高い支払額を1減らす均等化は、両者の差が2以上なら距離の降順列を改善する。そこで水位まで上限で打ち切り、残った端数だけ優先順に配る。

時間 $O(N\log N)$、空間 $O(N)$。
