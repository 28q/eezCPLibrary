---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_02.cpp
    title: tests/sequence_transforms/range2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentAndMergeMinimumOr.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentAndMergeMinimumOr.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdjacentAndMergeMinimumOr.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentAndMergeMinimumOr.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentAndMergeMinimumOr.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AndMergeOrPlan {\n  std::uint32_t value;\n  std::vector<int> ends;\n\
    };\n// ends gives exclusive ends of nonempty groups, each collapsed by AND.\n\
    inline AndMergeOrPlan adjacent_and_merge_minimum_or(const std::vector<std::uint32_t>\
    \ &a, int k) {\n  if (k < 0) {\n    throw std::invalid_argument(\"negative merge\
    \ budget\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  if (!n) {\n    return {0, {}};\n  }\n  int need = std::max(1, n - k);\n  const\
    \ auto groups = [&](std::uint32_t forbid, std::vector<int> *out) {\n    std::uint32_t\
    \ v = forbid;\n    int count = 0;\n    for (int i = 0; i < n; ++i) {\n      v\
    \ &= a[i];\n      if (!v) {\n        ++count;\n        v = forbid;\n        if\
    \ (out) {\n          out->push_back(i + 1);\n        }\n      }\n    }\n    if\
    \ (out && !out->empty()) {\n      out->back() = n; // append the uncut suffix\
    \ to a valid group\n    }\n    return count;\n  };\n  std::uint32_t mask = 0;\n\
    \  for (int i = 31; i >= 0; --i) {\n    auto cand = mask | (std::uint32_t{1} <<\
    \ i);\n    if (groups(cand, nullptr) >= need) {\n      mask = cand;\n    }\n \
    \ }\n  std::vector<int> ends;\n  groups(mask, &ends);\n  std::uint32_t value =\
    \ 0;\n  int l = 0;\n  for (auto r : ends) {\n    std::uint32_t v = ~std::uint32_t{0};\n\
    \    while (l < r) {\n      v &= a[l++];\n    }\n    value |= v;\n  }\n  return\
    \ {value, std::move(ends)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentAndMergeMinimumOr.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentAndMergeMinimumOr.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AndMergeOrPlan {\n  std::uint32_t value;\n  std::vector<int> ends;\n\
    };\n// ends gives exclusive ends of nonempty groups, each collapsed by AND.\n\
    inline AndMergeOrPlan adjacent_and_merge_minimum_or(const std::vector<std::uint32_t>\
    \ &a, int k) {\n  if (k < 0) {\n    throw std::invalid_argument(\"negative merge\
    \ budget\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  if (!n) {\n    return {0, {}};\n  }\n  int need = std::max(1, n - k);\n  const\
    \ auto groups = [&](std::uint32_t forbid, std::vector<int> *out) {\n    std::uint32_t\
    \ v = forbid;\n    int count = 0;\n    for (int i = 0; i < n; ++i) {\n      v\
    \ &= a[i];\n      if (!v) {\n        ++count;\n        v = forbid;\n        if\
    \ (out) {\n          out->push_back(i + 1);\n        }\n      }\n    }\n    if\
    \ (out && !out->empty()) {\n      out->back() = n; // append the uncut suffix\
    \ to a valid group\n    }\n    return count;\n  };\n  std::uint32_t mask = 0;\n\
    \  for (int i = 31; i >= 0; --i) {\n    auto cand = mask | (std::uint32_t{1} <<\
    \ i);\n    if (groups(cand, nullptr) >= need) {\n      mask = cand;\n    }\n \
    \ }\n  std::vector<int> ends;\n  groups(mask, &ends);\n  std::uint32_t value =\
    \ 0;\n  int l = 0;\n  for (auto r : ends) {\n    std::uint32_t v = ~std::uint32_t{0};\n\
    \    while (l < r) {\n      v &= a[l++];\n    }\n    value |= v;\n  }\n  return\
    \ {value, std::move(ends)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentAndMergeMinimumOr.hpp
  requiredBy:
  - tests/sequence_transforms/range2_02.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentAndMergeMinimumOr.hpp
layout: document
title: "\u96A3\u63A5AND\u7E2E\u7D04\u3067\u6B8B\u308B\u5217\u306EOR\u3092\u6700\u5C0F\
  \u5316\u3059\u308B"
---

符号なし32ビット列の隣接対をビットANDに置き換えて一個に縮める。高々 $K$ 回の縮約後、列全体のORの最小値を求める。

## API

`eez::daily::adjacent_and_merge_minimum_or(a,k)`

最小OR `value`、各縮約ブロックの排他的右端 `ends`。 負の予算は `invalid_argument`。空列は0。ブロック内を任意順で縮約すればよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NB)$ 時間・出力を含め $O(N)$ 空間。$B=32$。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentAndMergeMinimumOr.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=adjacent_and_merge_minimum_or({3,5,3,2,7},2);
    assert(x.value==3);
}
~~~

## 成立する理由

残す要素は連続ブロックのAND。消したいビット集合を固定し、そのビットがすべて消えた最初の位置で切るとブロック数が最大になる。早く切っても次の有効区間を左に延長でき、未完成の末尾は直前のブロックへ付け足せる。ブロック数が必要数以上なら消せるので、最上位ビットから順に試す。

**関連問題：** [LC3022](https://leetcode.com/problems/minimize-or-of-remaining-elements-using-operations/)
