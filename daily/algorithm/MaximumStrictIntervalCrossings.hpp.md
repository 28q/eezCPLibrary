---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_36.cpp
    title: tests/sequence_transforms/range2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumStrictIntervalCrossings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumStrictIntervalCrossings.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaximumStrictIntervalCrossings.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumStrictIntervalCrossings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumStrictIntervalCrossings.hpp.html\n\
    #pragma once\n#include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct StrictCrossingInterval {\n  int count, l, r;\n};\ninline StrictCrossingInterval\n\
    maximum_strict_interval_crossings(int bound, const std::vector<std::pair<int,\
    \ int>> &a) {\n  if (bound < 1) {\n    throw std::invalid_argument(\"empty interval\
    \ domain\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 8)) {\n    throw std::length_error(\"too many segments\");\n  }\n  using I\
    \ = std::int64_t;\n  using P = std::pair<int, int>;\n  std::vector<I> xs{0, 1,\
    \ bound};\n  for (auto [l, r] : a) {\n    if (l < 0 || l >= r || r > bound) {\n\
    \      throw std::invalid_argument(\"invalid interval\");\n    }\n    for (int\
    \ z : {l, r}) {\n      xs.push_back(z);\n      if (z < bound) {\n        xs.push_back(I(z)\
    \ + 1);\n      }\n    }\n  }\n  std::sort(xs.begin(), xs.end());\n  xs.erase(std::unique(xs.begin(),\
    \ xs.end()), xs.end());\n  int m = int(xs.size());\n  std::vector<std::vector<std::array<int,\
    \ 3>>> event(m + 1);\n  auto id = [&](I x) { return int(std::lower_bound(xs.begin(),\
    \ xs.end(), x) - xs.begin()); };\n  auto rect = [&](I la, I lb, I ra, I rb) {\n\
    \    int l = id(la), r = id(lb), p = id(ra), q = id(rb);\n    if (l < r && p <\
    \ q) {\n      event[l].push_back({p, q, 1});\n      event[r].push_back({p, q,\
    \ -1});\n    }\n  };\n  for (auto [l, r] : a) {\n    rect(0, l, I(l) + 1, r);\n\
    \    rect(I(l) + 1, r, I(r) + 1, I(bound) + 1);\n  }\n  std::vector<P> v;\n  for\
    \ (int j = 0; j < m; ++j) {\n    v.push_back({0, -j});\n  }\n  auto op = [](P\
    \ a, P b) { return std::max(a, b); };\n  auto map = [](int z, P p) {\n    p.first\
    \ += z;\n    return p;\n  };\n  auto compose = [](int f, int g) { return f + g;\
    \ };\n  auto tree = make_lazy_segment_tree<int>(std::move(v), P{-1, 0}, op, map,\
    \ compose);\n  StrictCrossingInterval best{0, 0, 1};\n  for (int i = 0; i + 1\
    \ < m; ++i) {\n    for (auto [l, r, x] : event[i]) {\n      tree.apply(l, r, x);\n\
    \    }\n    auto [k, rg] = tree.fold(i + 1, m);\n    if (k > best.count) {\n \
    \     best = {k, int(xs[i]), int(xs[-rg])};\n    }\n  }\n  return best;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MaximumStrictIntervalCrossings.hpp
  requiredBy:
  - tests/sequence_transforms/range2_36.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumStrictIntervalCrossings.hpp
layout: document
title: "\u771F\u306B\u4EA4\u5DEE\u3059\u308B\u65E2\u77E5\u533A\u9593\u304C\u6700\u591A\
  \u3068\u306A\u308B\u4E00\u533A\u9593\u3092\u9078\u3076"
---

整数範囲 $[0,B]$ の内側で一区間 $[l,r]$ を選ぶ。既知区間と端点の順番が厳密な交互になる個数を最大化し、同率なら $(l,r)$ の辞書順最小を求める。

## API

`eez::daily::maximum_strict_interval_crossings(bound,segments)`

最大個数と両端。端点の一致・包含・離れている場合はいずれも交差とみなさない。 境界 $B\ge1$、既知区間の両端も $0\le L<R\le B$。

**計算量：** 座標圧縮を含め $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumStrictIntervalCrossings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=maximum_strict_interval_crossings(6,{ {1,3},{2,4} }); assert(q.count==1 && q.l==0 && q.r==2);
}
~~~

## 成立する理由

入力の $[L,R]$ が寄与する選択 $(l,r)$ の領域は $l<L<r<R$ と $L<l<R<r$ の直積二つ。左端を掃きながら右端の寄与を区間加算する。比較は端点またはその直後でしか変わらず、交差数 0 しかない場合は $(0,1)$ が最小である。

**関連問題：** [ABC360F](https://atcoder.jp/contests/abc360/tasks/abc360_f)
