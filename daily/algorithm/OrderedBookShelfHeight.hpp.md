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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBookShelfHeight.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBookShelfHeight.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedBookShelfHeight.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBookShelfHeight.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBookShelfHeight.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BookShelfPlan {\n  std::int64_t height;\n  std::vector<int>\
    \ ends;\n};\ninline std::optional<BookShelfPlan>\nordered_book_shelf_height(const\
    \ std::vector<std::pair<int, int>> &a, int width) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (width\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive shelf width\");\n  }\n\
    \  bool can = true;\n  for (auto [w, h] : a) {\n    if (w <= 0 || h < 0) {\n \
    \     throw std::invalid_argument(\"invalid book\");\n    }\n    can &= w <= width;\n\
    \  }\n  if (!can) {\n    return std::nullopt;\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<int> par(n + 1);\n  std::vector<std::int64_t> dp(n + 1);\n  for\
    \ (int r = 1; r <= n; ++r) {\n    dp[r] = std::numeric_limits<std::int64_t>::max();\n\
    \    int h = 0;\n    std::int64_t w = 0;\n    for (int l = r - 1; l >= 0; --l)\
    \ {\n      w += a[l].first;\n      if (w > width) {\n        break;\n      }\n\
    \      h = std::max(h, a[l].second);\n      auto v = dp[l] + h;\n      if (v <\
    \ dp[r]) {\n        dp[r] = v;\n        par[r] = l;\n      }\n    }\n  }\n  std::vector<int>\
    \ out;\n  for (int r = n; r; r = par[r]) {\n    out.push_back(r);\n  }\n  std::reverse(out.begin(),\
    \ out.end());\n  return BookShelfPlan{dp[n], out};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBookShelfHeight.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBookShelfHeight.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BookShelfPlan {\n  std::int64_t height;\n  std::vector<int>\
    \ ends;\n};\ninline std::optional<BookShelfPlan>\nordered_book_shelf_height(const\
    \ std::vector<std::pair<int, int>> &a, int width) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (width\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive shelf width\");\n  }\n\
    \  bool can = true;\n  for (auto [w, h] : a) {\n    if (w <= 0 || h < 0) {\n \
    \     throw std::invalid_argument(\"invalid book\");\n    }\n    can &= w <= width;\n\
    \  }\n  if (!can) {\n    return std::nullopt;\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<int> par(n + 1);\n  std::vector<std::int64_t> dp(n + 1);\n  for\
    \ (int r = 1; r <= n; ++r) {\n    dp[r] = std::numeric_limits<std::int64_t>::max();\n\
    \    int h = 0;\n    std::int64_t w = 0;\n    for (int l = r - 1; l >= 0; --l)\
    \ {\n      w += a[l].first;\n      if (w > width) {\n        break;\n      }\n\
    \      h = std::max(h, a[l].second);\n      auto v = dp[l] + h;\n      if (v <\
    \ dp[r]) {\n        dp[r] = v;\n        par[r] = l;\n      }\n    }\n  }\n  std::vector<int>\
    \ out;\n  for (int r = n; r; r = par[r]) {\n    out.push_back(r);\n  }\n  std::reverse(out.begin(),\
    \ out.end());\n  return BookShelfPlan{dp[n], out};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedBookShelfHeight.hpp
  requiredBy:
  - tests/sequence_transforms/range2_09.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedBookShelfHeight.hpp
layout: document
title: "\u533A\u9593\u5185\u306E\u5E45\u7DCF\u548C\u5236\u7D04\u4ED8\u304D\u3067\u533A\
  \u9593\u6700\u5927\u5024\u306E\u548C\u3092\u6700\u5C0F\u5316\u3059\u308B\u5206\u5272"
---

各要素に幅と高さがある。各区間の幅和が上限以下となる連続分割を選び、区間ごとの最大高さの総和を最小化する。

## API

`eez::daily::ordered_book_shelf_height(books, width)`

最小高さと各段の右端（0 始まり、右端を含まない）。一冊でも幅が合わなければ `nullopt`。 本は `(厚み,高さ)`。厚み・段幅は正、高さは非負。違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedBookShelfHeight.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ordered_book_shelf_height({ {1,1},{2,3},{2,3},{1,1},{1,1},{1,1},{1,2} },4); assert(p && p->height==6);
}
~~~

## 成立する理由

最後の段の先頭を右から左へ列挙する。厚み和が幅を超えれば以降も不可能。その段の最大高さと、それ以前の全ての本を収める最適な高さの和を比較し、最良の区切りを逆にたどる。

**関連問題：** [LC1105](https://leetcode.com/problems/filling-bookcase-shelves/)
