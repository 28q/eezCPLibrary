---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WindowMinimumRemovalSpread.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowMinimumRemovalSpread.hpp
  bundledCode: "#line 2 \"daily/algorithm/WindowMinimumRemovalSpread.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowMinimumRemovalSpread.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WindowMinimumRemovalSpread.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::int64_t> window_minimum_removal_spread(const std::vector<int>\
    \ &a, int w,\n                                                               \
    \  int q) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (w <=\
    \ 0 || q <= 0) {\n    throw std::invalid_argument(\"positive width and removals\
    \ required\");\n  }\n  int n = static_cast<int>(a.size());\n  if (w > n || q >\
    \ n - w + 1) {\n    return std::nullopt;\n  }\n  auto thresholds = a;\n  std::sort(thresholds.begin(),\
    \ thresholds.end());\n  thresholds.erase(std::unique(thresholds.begin(), thresholds.end()),\
    \ thresholds.end());\n  std::int64_t best = std::numeric_limits<std::int64_t>::max();\n\
    \  for (int y : thresholds) {\n    std::vector<int> cand;\n    for (int i = 0;\
    \ i < n;) {\n      if (a[i] < y) {\n        ++i;\n        continue;\n      }\n\
    \      int l = i;\n      while (i < n && a[i] >= y) {\n        ++i;\n      }\n\
    \      if (i - l >= w) {\n        std::vector<int> block(a.begin() + l, a.begin()\
    \ + i);\n        std::sort(block.begin(), block.end());\n        cand.insert(cand.end(),\
    \ block.begin(), block.end() - (w - 1));\n      }\n    }\n    if (static_cast<int>(cand.size())\
    \ >= q) {\n      std::sort(cand.begin(), cand.end());\n      best = std::min(best,\
    \ std::int64_t(cand[q - 1]) - y);\n    }\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowMinimumRemovalSpread.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WindowMinimumRemovalSpread.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::int64_t> window_minimum_removal_spread(const std::vector<int>\
    \ &a, int w,\n                                                               \
    \  int q) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (w <=\
    \ 0 || q <= 0) {\n    throw std::invalid_argument(\"positive width and removals\
    \ required\");\n  }\n  int n = static_cast<int>(a.size());\n  if (w > n || q >\
    \ n - w + 1) {\n    return std::nullopt;\n  }\n  auto thresholds = a;\n  std::sort(thresholds.begin(),\
    \ thresholds.end());\n  thresholds.erase(std::unique(thresholds.begin(), thresholds.end()),\
    \ thresholds.end());\n  std::int64_t best = std::numeric_limits<std::int64_t>::max();\n\
    \  for (int y : thresholds) {\n    std::vector<int> cand;\n    for (int i = 0;\
    \ i < n;) {\n      if (a[i] < y) {\n        ++i;\n        continue;\n      }\n\
    \      int l = i;\n      while (i < n && a[i] >= y) {\n        ++i;\n      }\n\
    \      if (i - l >= w) {\n        std::vector<int> block(a.begin() + l, a.begin()\
    \ + i);\n        std::sort(block.begin(), block.end());\n        cand.insert(cand.end(),\
    \ block.begin(), block.end() - (w - 1));\n      }\n    }\n    if (static_cast<int>(cand.size())\
    \ >= q) {\n      std::sort(cand.begin(), cand.end());\n      best = std::min(best,\
    \ std::int64_t(cand[q - 1]) - y);\n    }\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WindowMinimumRemovalSpread.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WindowMinimumRemovalSpread.hpp
layout: document
title: "\u7A93\u6700\u5C0F\u5024\u306E\u9010\u6B21\u524A\u9664\u3067\u53D6\u308A\u9664\
  \u3044\u305F\u5024\u5E45\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

現存する長さ $K$ の窓を選び、その最小要素を一個取り除く。同値最小は任意に選べる。この操作を $Q$ 回行い、取り除いた値の最大値と最小値の差を最小化する。

## API

`eez::daily::window_minimum_removal_spread(a, width, q)`

最小の値幅。規定回数の操作が不可能なら `nullopt`。 幅と回数はともに正、非正なら `invalid_argument`。差は 64 bit。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/WindowMinimumRemovalSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(window_minimum_removal_spread({1,4,2,5},2,2)==1);
}
~~~

## 成立する理由

取る値の下限候補 $y$ を元の値から列挙する。$y$ 未満の点を含む窓では取れないため、$y$ 以上の極大連続区間ごとに独立になる。長さ $s$ の区間からは最大 $s-K+1$ 個を取れ、値が小さい順にそれだけ取ることも可能。全区間からの候補の $Q$ 番目と $y$ の差を比較する。最適解の実際の最小値も $y$ として試すので答えを逃さない。

**関連問題：** [ARC098E](https://atcoder.jp/contests/arc098/tasks/arc098_c)
