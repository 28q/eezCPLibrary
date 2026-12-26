---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_23.cpp
    title: tests/sequence_transforms/range2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicNondecreasingSubarrayCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicNondecreasingSubarrayCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DynamicNondecreasingSubarrayCount.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicNondecreasingSubarrayCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicNondecreasingSubarrayCount.hpp.html\n\
    #pragma once\n#include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass DynamicNondecreasingSubarrayCount\
    \ {\n  struct Node {\n    int n = 0, prefix = 0, suffix = 0, l = 0, r = 0;\n \
    \   std::int64_t count = 0;\n  };\n  struct Merge {\n    Node operator()(const\
    \ Node &a, const Node &b) const {\n      if (!a.n) {\n        return b;\n    \
    \  }\n      if (!b.n) {\n        return a;\n      }\n      bool join = a.r <=\
    \ b.l;\n      return {a.n + b.n,\n              a.prefix + (a.prefix == a.n &&\
    \ join ? b.prefix : 0),\n              b.suffix + (b.suffix == b.n && join ? a.suffix\
    \ : 0),\n              a.l,\n              b.r,\n              a.count + b.count\
    \ + (join ? static_cast<std::int64_t>(a.suffix) * b.prefix : 0)};\n    }\n  };\n\
    \  static Node point(int v) { return {1, 1, 1, v, v, 1}; }\n  static std::vector<Node>\
    \ nodes(const std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    std::vector<Node>\
    \ v;\n    v.reserve(a.size());\n    for (int x : a) {\n      v.push_back(point(x));\n\
    \    }\n    return v;\n  }\n  SegmentTree<Node, Merge> tree_;\n\npublic:\n  explicit\
    \ DynamicNondecreasingSubarrayCount(const std::vector<int> &a)\n      : tree_(nodes(a),\
    \ Node{}, Merge{}) {}\n  void set(int i, int x) {\n    if (i < 0) {\n      throw\
    \ std::out_of_range(\"negative index\");\n    }\n    tree_.set(i, point(x));\n\
    \  }\n  std::int64_t count(int l, int r) const {\n    if (l < 0 || r < l) {\n\
    \      throw std::out_of_range(\"invalid range\");\n    }\n    return tree_.fold(l,\
    \ r).count;\n  }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DynamicNondecreasingSubarrayCount.hpp
  requiredBy:
  - tests/sequence_transforms/range2_23.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DynamicNondecreasingSubarrayCount.hpp
layout: document
title: "\u4E00\u70B9\u66F4\u65B0\u3057\u306A\u304C\u3089\u6307\u5B9A\u533A\u9593\u5185\
  \u306E\u975E\u6E1B\u5C11\u90E8\u5206\u5217\u3092\u6570\u3048\u308B"
---

整数列の一点を任意の値に置き換えながら、指定区間に含まれる非空の非減少な**連続**部分列の個数を求める。

## API

`eez::daily::DynamicNondecreasingSubarrayCount(a); set(i,x); count(l,r)`

半開区間の答えを符号付き64ビットで返す。 空区間の答えは零。両端の値が等しい場合も連結できる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、更新・問い合わせ $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/DynamicNondecreasingSubarrayCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DynamicNondecreasingSubarrayCount q({2,1,3}); assert(q.count(0,3)==4); q.set(0,1); assert(q.count(0,3)==6);
}
~~~

## 成立する理由

各区間に非減少な接頭辞・接尾辞の長さと全区間数を持つ。隣の境界で値が非減少なら、左の接尾長と右の接頭長の積だけ境界をまたぐ区間が増える。順序を保ってセグメント木で集約する。

**関連問題：** [CF1567E](https://codeforces.com/contest/1567/problem/E)
