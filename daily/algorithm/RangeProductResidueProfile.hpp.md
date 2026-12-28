---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_57.cpp
    title: tests/sequence_transforms/range2_57.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RangeProductResidueProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeProductResidueProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RangeProductResidueProfile.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeProductResidueProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RangeProductResidueProfile.hpp.html\n\
    #pragma once\n#include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass RangeProductResidueProfile\
    \ {\n  using U = std::uint64_t;\n\npublic:\n  struct Profile {\n    int product;\n\
    \    std::vector<U> prefix, suffix, windows;\n  };\n\nprivate:\n  struct Join\
    \ {\n    int m;\n    Profile operator()(const Profile &a, const Profile &b) const\
    \ {\n      Profile c{a.product * b.product % m, a.prefix, b.suffix, a.windows};\n\
    \      for (int i = 0; i < m; ++i) {\n        c.windows[i] += b.windows[i];\n\
    \        c.prefix[a.product * i % m] += b.prefix[i];\n        c.suffix[b.product\
    \ * i % m] += a.suffix[i];\n        for (int j = 0; j < m; ++j) {\n          c.windows[i\
    \ * j % m] += a.suffix[i] * b.prefix[j];\n        }\n      }\n      return c;\n\
    \    }\n  };\n  int m_;\n  SegmentTree<Profile, Join> tree;\n  static Profile\
    \ empty(int m) {\n    if (m < 1 || m > 32) {\n      throw std::invalid_argument(\"\
    modulus must be 1..32\");\n    }\n    return {1 % m, std::vector<U>(m), std::vector<U>(m),\
    \ std::vector<U>(m)};\n  }\n  static Profile one(int x, int m) {\n    auto p =\
    \ empty(m);\n    int r = x % m;\n    if (r < 0) {\n      r += m;\n    }\n    p.product\
    \ = r;\n    p.prefix[r] = p.suffix[r] = p.windows[r] = 1;\n    return p;\n  }\n\
    \  static std::vector<Profile> leaves(const std::vector<int> &a, int m) {\n  \
    \  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n      throw\
    \ std::length_error(\"sequence too long\");\n    }\n    std::vector<Profile> v;\n\
    \    v.reserve(a.size());\n    for (int x : a) {\n      v.push_back(one(x, m));\n\
    \    }\n    return v;\n  }\n\npublic:\n  RangeProductResidueProfile(const std::vector<int>\
    \ &a, int m)\n      : m_(m), tree(leaves(a, m), empty(m), Join{m}) {}\n  void\
    \ set(std::size_t i, int x) { tree.set(i, one(x, m_)); }\n  Profile query(std::size_t\
    \ l, std::size_t r) const { return tree.fold(l, r); }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RangeProductResidueProfile.hpp
  requiredBy:
  - tests/sequence_transforms/range2_57.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RangeProductResidueProfile.hpp
layout: document
title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u533A\u9593\u3067\u7A4D\u306E\u5270\u4F59\u5225\
  \u306B\u90E8\u5206\u533A\u9593\u3092\u6570\u3048\u308B"
---

小さい法と整数列に対して、点を変更しながら任意の半開区間の非空接頭辞・接尾辞・全部分区間の積を剰余別に数える。

## API

`eez::daily::RangeProductResidueProfile(a,m)`

query(l,r) は product, prefix, suffix, windows。set(i,x) は点代入。空区間の部分区間数は0。 $1\le M\le32$。値は負でもよく、整数積そのものは作らない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(NM^2)$、照会・更新 $O(M^2\log N)$、空間 $O(NM)$。

## 使用例

~~~cpp
#include "daily/algorithm/RangeProductResidueProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RangeProductResidueProfile t({2,3,4},3); auto q=t.query(0,3); assert(q.windows[0]==4); t.set(1,2); assert(t.query(0,3).windows[0]==0);
}
~~~

## 成立する理由

隣接する二領域を結ぶと、境界をまたぐ各区間は左の非空接尾辞と右の非空接頭辞の組に一意に対応する。各剰余の組を掛けて分類する。この集計をセグメント木に載せる。

**関連問題：** [LC3524](https://leetcode.com/problems/find-x-value-of-array-i/)
