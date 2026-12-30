---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_34.cpp
    title: tests/sequence_transforms/range2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RightwardHigherMeetingIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightwardHigherMeetingIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RightwardHigherMeetingIndex.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightwardHigherMeetingIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RightwardHigherMeetingIndex.hpp.html\n\
    #pragma once\n#include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass RightwardHigherMeetingIndex\
    \ {\n  struct Max {\n    int operator()(int x, int y) const { return std::max(x,\
    \ y); }\n  };\n  SegmentTree<int, Max> tree_;\n  static auto valid(const std::vector<int>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    return\
    \ a;\n  }\n\npublic:\n  explicit RightwardHigherMeetingIndex(const std::vector<int>\
    \ &a)\n      : tree_(valid(a), std::numeric_limits<int>::min(), Max{}) {}\n  void\
    \ set(int i, int h) { tree_.set(i, h); }\n  int meet(int i, int j) const {\n \
    \   if (j < i) {\n      std::swap(i, j);\n    }\n    int a = tree_.get(i), b =\
    \ tree_.get(j);\n    if (i == j || a < b) {\n      return j;\n    }\n    auto\
    \ pos = tree_.max_right(j + 1, [&](int m) { return m <= a; });\n    return pos\
    \ == tree_.size() ? -1 : int(pos);\n  }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RightwardHigherMeetingIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_34.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RightwardHigherMeetingIndex.hpp
layout: document
title: "\u53F3\u65B9\u5411\u306E\u53B3\u5BC6\u5897\u52A0\u5024\u3078\u306E\u79FB\u52D5\
  \u3067\u4E8C\u59CB\u70B9\u304B\u3089\u5171\u901A\u5230\u9054\u3059\u308B\u6700\u5DE6\
  \u4F4D\u7F6E"
---

列の各位置から、自分より右かつ値が厳密に大きい位置に何度でも移れる。二つの出発位置から共に到達できる最左位置を、値の一点変更も許して求める。

## API

`eez::daily::RightwardHigherMeetingIndex(a); set(i,h); meet(i,j)`

到達可能な最左の添字。不可能なら -1。同じ位置から出発すればそこが答え。 高さは任意の int、添字は 0 始まり。出発点にとどまる選択もある。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、更新・照会 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RightwardHigherMeetingIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RightwardHigherMeetingIndex p({6,4,8,5,2,7}); assert(p.meet(0,3)==5); p.set(3,9); assert(p.meet(0,3)==3);
}
~~~

## 成立する理由

跳躍に距離制限がないので、出発点より右の高い位置には直接移れる。右側の出発点で出会えなければ、両方より高い最初の位置を区間最大木で探す。

**関連問題：** [LC2940](https://leetcode.com/problems/find-building-where-alice-and-bob-can-meet/)
