---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SignedRowColumnCollection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedRowColumnCollection.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SignedRowColumnCollection.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedRowColumnCollection.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedRowColumnCollection.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/MaxFlow.hpp\"\
    \nnamespace eez::daily::board {\nstruct SignedLineCollection {\n  std::int64_t\
    \ score;\n  std::vector<int> rows, columns;\n};\ninline SignedLineCollection signed_row_column_collection(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  if (std::int64_t(h) + w +\
    \ 2 >= std::numeric_limits<int>::max()) {\n    throw std::length_error(\"vertices\"\
    );\n  }\n  using L = std::int64_t;\n  L positive = 0;\n  for (auto &row : a) {\n\
    \    for (int x : row) {\n      if (x > 0) {\n        positive += x;\n      }\n\
    \    }\n  }\n  int src = h + w, dst = src + 1;\n  eez::daily::MaxFlow f(dst +\
    \ 1);\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n  \
    \    int v = a[r][c];\n      if (v >= 0) {\n        f.add_edge(h + c, r, v);\n\
    \      } else {\n        f.add_edge(r, dst, -L(v));\n        f.add_edge(src, h\
    \ + c, -L(v));\n        f.add_edge(r, h + c, positive + 1);\n      }\n    }\n\
    \  }\n  L flow = f.flow(src, dst);\n  auto side = f.min_cut(src);\n  SignedLineCollection\
    \ ans{positive - flow, {}, {}};\n  for (int r = 0; r < h; ++r) {\n    if (side[r])\
    \ {\n      ans.rows.push_back(r);\n    }\n  }\n  for (int c = 0; c < w; ++c) {\n\
    \    if (!side[h + c]) {\n      ans.columns.push_back(c);\n    }\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/SignedRowColumnCollection.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SignedRowColumnCollection.hpp
layout: document
title: "\u8CA0\u306E\u30BB\u30EB\u3067\u4EA4\u5DEE\u305B\u305A\u884C\u3068\u5217\u306E\
  \u548C\u96C6\u5408\u306E\u5F97\u70B9\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数盤で任意の行と列を選び、その和集合に含まれる値を一度ずつ足す。負のセルの行と列を同時に選ぶことは禁止するとき、最大得点と選択を求める。

## API

`signed_row_column_collection(score)`。全く選ばないことも可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SignedRowColumnCollection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto s=signed_row_column_collection({{4,-3},{-2,5}}); assert(s.score==4);
}
~~~
{% endraw %}

## 正当性

正のセルについて、行も列も取らなければその正点を失う。負のセルのペナルティは行を取った分と列を取った分に線形に分け、両方取る組合せには十分大きな罰を課す。行を選ぶ側と列を選ぶ側を逆側に置くとこれら全てをカットで表現できる。

## 計算量・制約

$V=H+W+2,E=O(HW+H+W)$ として時間 $O(V^2E)$、空間 $O(V+E)$。
