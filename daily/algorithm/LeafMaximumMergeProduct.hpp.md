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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeafMaximumMergeProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafMaximumMergeProduct.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeafMaximumMergeProduct.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafMaximumMergeProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeafMaximumMergeProduct.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ leaf_maximum_merge_product(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"positive leaf\
    \ values required\");\n    }\n  }\n  std::vector<std::int64_t> st{std::numeric_limits<std::int64_t>::max()};\n\
    \  std::int64_t sum = 0;\n  auto pay = [&](std::int64_t value) {\n    if (value\
    \ > std::numeric_limits<std::int64_t>::max() - sum) {\n      throw std::overflow_error(\"\
    minimum cost too large\");\n    }\n    sum += value;\n  };\n  for (int x : a)\
    \ {\n    while (st.back() <= x) {\n      auto v = st.back();\n      st.pop_back();\n\
    \      pay(v * std::min<std::int64_t>(st.back(), x));\n    }\n    st.push_back(x);\n\
    \  }\n  while (st.size() > 2) {\n    auto v = st.back();\n    st.pop_back();\n\
    \    pay(v * st.back());\n  }\n  return sum;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafMaximumMergeProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeafMaximumMergeProduct.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ leaf_maximum_merge_product(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"positive leaf\
    \ values required\");\n    }\n  }\n  std::vector<std::int64_t> st{std::numeric_limits<std::int64_t>::max()};\n\
    \  std::int64_t sum = 0;\n  auto pay = [&](std::int64_t value) {\n    if (value\
    \ > std::numeric_limits<std::int64_t>::max() - sum) {\n      throw std::overflow_error(\"\
    minimum cost too large\");\n    }\n    sum += value;\n  };\n  for (int x : a)\
    \ {\n    while (st.back() <= x) {\n      auto v = st.back();\n      st.pop_back();\n\
    \      pay(v * std::min<std::int64_t>(st.back(), x));\n    }\n    st.push_back(x);\n\
    \  }\n  while (st.size() > 2) {\n    auto v = st.back();\n    st.pop_back();\n\
    \    pay(v * st.back());\n  }\n  return sum;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeafMaximumMergeProduct.hpp
  requiredBy:
  - tests/sequence_transforms/range2_09.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeafMaximumMergeProduct.hpp
layout: document
title: "\u8449\u306E\u9806\u756A\u3092\u4FDD\u3063\u3066\u5B50\u5B6B\u6700\u5927\u5024\
  \u306E\u7A4D\u306B\u3088\u308B\u6728\u306E\u5408\u8A08\u3092\u6700\u5C0F\u5316"
---

隣接する二ブロックを結合し、左右のブロックそれぞれの最大葉値を掛けた費用を払う。正整数の葉列を一つの木に結合する最小総費用を求める。

## API

`eez::daily::leaf_maximum_merge_product(a)`

最小の内部ノード費用合計。 葉値は正。0 以下は `invalid_argument`。最小費用の合計が 64 bit で表せない場合は `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/LeafMaximumMergeProduct.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(leaf_maximum_merge_product({6,2,4})==32);
}
~~~

## 成立する理由

局所最小の葉値 $v$ が初めてより大きな値の陰に入る際、相手は両隣の小さい方以上であり、それと直接組めばその下界を満たして他の最大値を変えない。非増加スタックで右隣が判明した局所最小を順次取り除く。最後に残った降順列では右端から左隣に併合する。

**関連問題：** [LC1130](https://leetcode.com/problems/minimum-cost-tree-from-leaf-values/)
