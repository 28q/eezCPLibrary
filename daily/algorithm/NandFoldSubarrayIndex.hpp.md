---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_28.cpp
    title: tests/sequence_transforms/range2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NandFoldSubarrayIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NandFoldSubarrayIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NandFoldSubarrayIndex.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NandFoldSubarrayIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NandFoldSubarrayIndex.hpp.html\n\
    #pragma once\n#include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass NandFoldSubarrayIndex\
    \ {\n  using I = std::int64_t;\n  struct Node {\n    std::array<int, 2> f{0, 1};\n\
    \    std::array<I, 2> prefix{}, suffix{};\n    I count = 0;\n  };\n  struct Merge\
    \ {\n    Node operator()(const Node &a, const Node &b) const {\n      Node c;\n\
    \      c.suffix = b.suffix;\n      c.count = a.count + b.count;\n      for (int\
    \ x = 0; x < 2; ++x) {\n        c.f[x] = b.f[a.f[x]];\n        c.prefix[x] = a.prefix[x]\
    \ + b.prefix[a.f[x]];\n        c.suffix[b.f[x]] += a.suffix[x];\n        c.count\
    \ += a.suffix[x] * b.prefix[x];\n      }\n      return c;\n    }\n  };\n  SegmentTree<Node,\
    \ Merge> tree_;\n  static Node leaf(int bit) {\n    if (bit != 0 && bit != 1)\
    \ {\n      throw std::invalid_argument(\"not a bit\");\n    }\n    Node s;\n \
    \   s.f = {1, 1 - bit};\n    s.prefix = {1, 1 - bit};\n    s.suffix[bit] = 1;\n\
    \    s.count = bit;\n    return s;\n  }\n  static std::vector<Node> build(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    std::vector<Node>\
    \ out;\n    out.reserve(a.size());\n    for (int b : a) {\n      out.push_back(leaf(b));\n\
    \    }\n    return out;\n  }\n\npublic:\n  explicit NandFoldSubarrayIndex(const\
    \ std::vector<int> &a) : tree_(build(a), Node{}, Merge{}) {}\n  void set(int i,\
    \ int b) { tree_.set(i, leaf(b)); }\n  I count(int l, int r) const { return tree_.fold(l,\
    \ r).count; }\n  I total() const { return tree_.all_fold().count; }\n};\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NandFoldSubarrayIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_28.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NandFoldSubarrayIndex.hpp
layout: document
title: "\u5DE6\u304B\u3089 NAND \u3092\u7573\u3093\u3067 1 \u306B\u306A\u308B\u90E8\
  \u5206\u533A\u9593\u306E\u500B\u6570"
---

ビット列と一点代入に対して、指定区間に含まれる非空部分区間のうち、左から順に NAND を適用して結果が 1 になる個数を求める。

## API

`eez::daily::NandFoldSubarrayIndex(a); set(i,bit); count(l,r); total()`

半開区間の個数を int64_t で返す。長さ 1 の結果は元のビット。全体の個数も得られる。 入力値は 0 または 1。部分区間の括弧付けは必ず左結合。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、更新・区間照会 $O(\log N)$、全体照会 $O(1)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/NandFoldSubarrayIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    NandFoldSubarrayIndex p({1,1,0}); assert(p.total()==4); p.set(1,0); assert(p.count(0,2)==2);
}
~~~

## 成立する理由

各節点が前から来る 0/1 をどちらに移すかと、各入力で 1 にする接頭辞数を持つ。左の接尾辞結果と右の接頭辞数を掛ければ境界をまたぐ部分区間を重複なく数えられる。NAND 自体の結合法則は仮定しない。

**関連問題：** [ABC310E](https://atcoder.jp/contests/abc310/tasks/abc310_e)
