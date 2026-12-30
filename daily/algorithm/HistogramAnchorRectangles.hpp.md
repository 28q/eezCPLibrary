---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarrayExtremaProfile.hpp
    title: "\u5168\u533A\u9593\u9577\u5225\u306E\u533A\u9593\u6700\u5C0F\u5024\u30FB\
      \u6700\u5927\u5024\u306E\u7DCF\u548C\u3068\u6975\u5024"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_52.cpp
    title: tests/sequence_transforms/range2_52.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HistogramAnchorRectangles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HistogramAnchorRectangles.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/HistogramAnchorRectangles.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HistogramAnchorRectangles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HistogramAnchorRectangles.hpp.html\n\
    #pragma once\n#include \"SubarrayExtremaProfile.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AnchorRectangle {\n  std::int64_t area;\n  int l, r;\n};\ninline std::vector<AnchorRectangle>\
    \ histogram_anchor_rectangles(const std::vector<int> &h) {\n  using I = std::int64_t;\n\
    \  if (h.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  for (int x : h) {\n    if\
    \ (x < 0) {\n      throw std::invalid_argument(\"negative height\");\n    }\n\
    \  }\n  int n = int(h.size());\n  SubarrayExtremaProfile<int> owners(h);\n  using\
    \ T = std::tuple<I, int, int>;\n  std::vector<std::vector<T>> bucket(n);\n  for\
    \ (int i = 0; i < n; ++i) {\n    auto p = owners.span(i);\n    int l = int(p.left),\
    \ r = int(p.right);\n    bucket[l].emplace_back(I(r - l) * h[i], l, r);\n  }\n\
    \  std::priority_queue<T> heap;\n  std::vector<AnchorRectangle> out;\n  for (int\
    \ i = 0; i < n; ++i) {\n    for (auto v : bucket[i]) {\n      heap.push(v);\n\
    \    }\n    while (std::get<2>(heap.top()) <= i) {\n      heap.pop();\n    }\n\
    \    auto [s, l, r] = heap.top();\n    out.push_back({s, l, r});\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/SubarrayExtremaProfile.hpp
  isVerificationFile: false
  path: daily/algorithm/HistogramAnchorRectangles.hpp
  requiredBy:
  - tests/sequence_transforms/range2_52.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HistogramAnchorRectangles.hpp
layout: document
title: "\u6307\u5B9A\u6DFB\u5B57\u3092\u542B\u3080\u30D2\u30B9\u30C8\u30B0\u30E9\u30E0\
  \u5185\u306E\u6700\u5927\u9577\u65B9\u5F62"
---

非負の高さからなるヒストグラムに対して、各位置を必ずまたぐ長方形の最大面積とその区間をすべて求める。

## API

`eez::daily::histogram_anchor_rectangles(h)`

各要素の area は面積、[l,r) はその位置を含む実現区間。 高さは非負の int。複数解ではいずれか一つを返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/HistogramAnchorRectangles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=histogram_anchor_rectangles({2,1,3}); assert(v[0].area==3 && v[1].area==3);
}
~~~

## 成立する理由

各棒が区間最小値を代表できる範囲を既存の単調スタックで求める。高さが非負なのでその全幅が最善。各位置を含む代表範囲のうち面積最大のものを、左からの掃引と最大ヒープで選ぶ。

**関連問題：** [LC1793](https://leetcode.com/problems/maximum-score-of-a-good-subarray/)
