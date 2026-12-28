---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_58.cpp
    title: tests/sequence_transforms/range2_58.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicStrictExtremaCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicStrictExtremaCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DynamicStrictExtremaCounts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicStrictExtremaCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicStrictExtremaCounts.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass DynamicStrictExtremaCounts\
    \ {\n  std::vector<int> a;\n  FenwickTree<int> peaks, valleys;\n  std::pair<int,\
    \ int> flags(int i) const {\n    if (i < 1 || i + 1 >= int(a.size())) {\n    \
    \  return {0, 0};\n    }\n    return {a[i] > a[i - 1] && a[i] > a[i + 1], a[i]\
    \ < a[i - 1] && a[i] < a[i + 1]};\n  }\n\npublic:\n  explicit DynamicStrictExtremaCounts(std::vector<int>\
    \ v)\n      : a(std::move(v)), peaks(a.size()), valleys(a.size()) {\n    if (a.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n      throw std::length_error(\"\
    sequence too long\");\n    }\n    for (int i = 1; i + 1 < int(a.size()); ++i)\
    \ {\n      auto [p, q] = flags(i);\n      if (p) {\n        peaks.add(i, 1);\n\
    \      }\n      if (q) {\n        valleys.add(i, 1);\n      }\n    }\n  }\n  void\
    \ set(int i, int value) {\n    if (i < 0 || i >= int(a.size())) {\n      throw\
    \ std::out_of_range(\"position\");\n    }\n    a[i] = value;\n    for (int j =\
    \ std::max(1, i - 1); j <= i + 1 && j + 1 < int(a.size()); ++j) {\n      auto\
    \ [p, q] = flags(j);\n      peaks.set(j, p);\n      valleys.set(j, q);\n    }\n\
    \  }\n  std::pair<int, int> query(int l, int r) const {\n    if (l < 0 || r <\
    \ l || r > int(a.size())) {\n      throw std::out_of_range(\"range\");\n    }\n\
    \    if (r - l < 3) {\n      return {0, 0};\n    }\n    return {peaks.sum(l +\
    \ 1, r - 1), valleys.sum(l + 1, r - 1)};\n  }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DynamicStrictExtremaCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_58.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DynamicStrictExtremaCounts.hpp
layout: document
title: "\u70B9\u5909\u66F4\u4ED8\u304D\u533A\u9593\u306E\u5185\u5074\u306E\u53B3\u5BC6\
  \u306A\u5C71\u3068\u8C37\u3092\u6570\u3048\u308B"
---

整数列の一点を変更しながら、指定半開区間の両端を除く位置で、両隣より大きい点と両隣より小さい点を数える。

## API

`eez::daily::DynamicStrictExtremaCounts(a)`

query(l,r) の first は山、second は谷。set(i,value) が点代入。 等高の隣接点は山・谷にならない。区間長が3未満なら双方0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、更新・照会 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/DynamicStrictExtremaCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DynamicStrictExtremaCounts z({2,0,3,1}); assert(z.query(0,4).first==1 && z.query(0,4).second==1);
}
~~~

## 成立する理由

山と谷のフラグを独立な Fenwick 木で管理する。値変更でフラグが変わるのは変更位置とその左右だけ。照会時には区間の両端でない位置のフラグを合計する。

**関連問題：** [LC3187](https://leetcode.com/problems/peaks-in-array/)
