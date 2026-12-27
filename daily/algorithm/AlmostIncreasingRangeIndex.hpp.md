---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_27.cpp
    title: tests/sequence_transforms/range2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlmostIncreasingRangeIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlmostIncreasingRangeIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlmostIncreasingRangeIndex.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlmostIncreasingRangeIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlmostIncreasingRangeIndex.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass AlmostIncreasingRangeIndex\
    \ {\n  std::vector<int> a_;\n  FenwickTree<int> tree_;\n  static std::vector<int>\
    \ flags(const std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    std::vector<int>\
    \ f(a.size());\n    for (int i = 1; i + 1 < (int)a.size(); ++i) {\n      f[i]\
    \ = a[i - 1] >= a[i] && a[i] >= a[i + 1];\n    }\n    return f;\n  }\n  int flag(int\
    \ i) const { return a_[i - 1] >= a_[i] && a_[i] >= a_[i + 1]; }\n\npublic:\n \
    \ explicit AlmostIncreasingRangeIndex(const std::vector<int> &a) : a_(a), tree_(flags(a))\
    \ {}\n  void set(int i, int x) {\n    int n = (int)a_.size();\n    if (i < 0 ||\
    \ i >= n) {\n      throw std::out_of_range(\"invalid index\");\n    }\n    int\
    \ lo = std::max(1, i - 1), hi = std::min(n - 2, i + 1);\n    for (int j = lo;\
    \ j <= hi; ++j) {\n      tree_.add(j, -flag(j));\n    }\n    a_[i] = x;\n    for\
    \ (int j = lo; j <= hi; ++j) {\n      tree_.add(j, flag(j));\n    }\n  }\n  int\
    \ length(int l, int r) const {\n    if (l < 0 || r < l || r > (int)a_.size())\
    \ {\n      throw std::out_of_range(\"invalid range\");\n    }\n    if (r - l <=\
    \ 2) {\n      return r - l;\n    }\n    return r - l - tree_.sum(l + 1, r - 1);\n\
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AlmostIncreasingRangeIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_27.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlmostIncreasingRangeIndex.hpp
layout: document
title: "\u4E00\u70B9\u66F4\u65B0\u3057\u306A\u304C\u3089\u975E\u5897\u52A0\u4E09\u9023\
  \u3092\u542B\u307E\u306A\u3044\u6700\u9577\u90E8\u5206\u5217\u3092\u6C42\u3081\u308B"
---

整数列の各区間から選ぶ部分列に、三つ続けて非増加となる位置がないようにする。最長部分列長を取得し、一点の値も更新できる。

## API

`eez::daily::AlmostIncreasingRangeIndex(a); set(i,x); length(l,r)`

指定半開区間で残せる最大の要素数。 同値も非増加に含める。長さ二以下なら全点を残せる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、更新・問い合わせ $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/AlmostIncreasingRangeIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    AlmostIncreasingRangeIndex p({3,2,1,2,1}); assert(p.length(0,5)==4); p.set(1,0); assert(p.length(0,5)==5);
}
~~~

## 成立する理由

各極大な非増加の連では高々二点を残せる。最初と最後だけを残せば異なる連の境目は厳密増加なので十分。このため内部で両隣と三連を作る中心の個数だけ区間長から引く。変更で影響する中心は高々三つ。

**関連問題：** [CF1817A](https://codeforces.com/contest/1817/problem/A)
