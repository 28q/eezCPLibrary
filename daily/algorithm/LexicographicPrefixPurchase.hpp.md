---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_09.cpp
    title: tests/sequence_transforms/range2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicPrefixPurchase.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicPrefixPurchase.hpp
  bundledCode: "#line 2 \"daily/algorithm/LexicographicPrefixPurchase.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicPrefixPurchase.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicPrefixPurchase.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\
    \ lexicographic_prefix_purchase(const std::vector<int> &a,\n                 \
    \                                               std::uint64_t budget) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<int> last;\n  for (int i = n - 1; i >= 0; --i) {\n    if (a[i]\
    \ <= 0) {\n      throw std::invalid_argument(\"positive prices required\");\n\
    \    }\n    if (last.empty() || a[i] < a[last.back()]) {\n      last.push_back(i);\n\
    \    }\n  }\n  std::reverse(last.begin(), last.end());\n  std::vector<std::uint64_t>\
    \ out(n);\n  int l = 0, prev = 0;\n  std::uint64_t count = std::numeric_limits<std::uint64_t>::max();\n\
    \  for (int r : last) {\n    auto delta = static_cast<unsigned>(a[r] - prev);\n\
    \    count = std::min(count, budget / delta);\n    budget -= count * delta;\n\
    \    std::fill(out.begin() + l, out.begin() + r + 1, count);\n    l = r + 1;\n\
    \    prev = a[r];\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicPrefixPurchase.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicPrefixPurchase.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\
    \ lexicographic_prefix_purchase(const std::vector<int> &a,\n                 \
    \                                               std::uint64_t budget) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<int> last;\n  for (int i = n - 1; i >= 0; --i) {\n    if (a[i]\
    \ <= 0) {\n      throw std::invalid_argument(\"positive prices required\");\n\
    \    }\n    if (last.empty() || a[i] < a[last.back()]) {\n      last.push_back(i);\n\
    \    }\n  }\n  std::reverse(last.begin(), last.end());\n  std::vector<std::uint64_t>\
    \ out(n);\n  int l = 0, prev = 0;\n  std::uint64_t count = std::numeric_limits<std::uint64_t>::max();\n\
    \  for (int r : last) {\n    auto delta = static_cast<unsigned>(a[r] - prev);\n\
    \    count = std::min(count, budget / delta);\n    budget -= count * delta;\n\
    \    std::fill(out.begin() + l, out.begin() + r + 1, count);\n    l = r + 1;\n\
    \    prev = a[r];\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LexicographicPrefixPurchase.hpp
  requiredBy:
  - tests/sequence_transforms/range2_09.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LexicographicPrefixPurchase.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u3092\u4E88\u7B97\u5185\u3067\u8CB7\u3063\u3066\u5F97\u308B\
  \u52A0\u7B97\u5217\u3092\u8F9E\u66F8\u9806\u6700\u5927\u306B\u3059\u308B"
---

長さごとに価格が定まる接頭辞への $+1$ を予算内で何度でも買える。ゼロ列から作れる辞書順最大の列を求める。

## API

`eez::daily::lexicographic_prefix_purchase(costs, budget)`

辞書順最大の各位置の値。隣との差（最後は値そのもの）が各接頭辞の購入回数になる。 価格は全て正。0 以下は `invalid_argument`。予算・購入回数は `uint64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/LexicographicPrefixPurchase.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=lexicographic_prefix_purchase({2,4,5},12); assert(p==std::vector<std::uint64_t>({6,0,0}));
}
~~~

## 成立する理由

右に同価格以下の接頭辞があればそちらへの買い替えが常に有利。右からの厳密最安点だけを残すと価格が増加する。最安を最大回数買って先頭を確定し、残予算で次の長さへ差額だけを払って可能な限り昇格させる。この昇格は既に確定した成分を変えない。

**関連問題：** [CF1870D](https://codeforces.com/problemset/problem/1870/D)
