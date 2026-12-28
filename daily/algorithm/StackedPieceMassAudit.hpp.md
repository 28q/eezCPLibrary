---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_45.cpp
    title: tests/sequence_grid2_45.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_45_samples.cpp
    title: tests/sequence_grid2_45_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StackedPieceMassAudit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedPieceMassAudit.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StackedPieceMassAudit.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StackedPieceMassAudit.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedPieceMassAudit.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct StackedMassItem {\n  int parent = -2, lo = 0, hi = 0;\n  std::int64_t\
    \ mass = 0, twice_moment = 0;\n  bool stable = false;\n};\nstruct StackedMassReport\
    \ {\n  bool stable;\n  std::vector<StackedMassItem> pieces;\n};\ninline StackedMassReport\
    \ stacked_piece_mass_audit(const Bits &b) {\n  auto [h, w] = detail::shape(b);\n\
    \  std::vector<int> id(h * w, -1);\n  StackedMassReport z{true, {}};\n  for (int\
    \ p = 0; p < h * w; ++p) {\n    if (id[p] < 0 && b[p / w][p % w] != '.') {\n \
    \     int k = z.pieces.size();\n      auto &t = z.pieces.emplace_back();\n   \
    \   t.lo = w;\n      std::vector<int> q{p};\n      id[p] = k;\n      for (std::size_t\
    \ j = 0; j < q.size(); ++j) {\n        int r = q[j] / w, c = q[j] % w;\n     \
    \   ++t.mass;\n        t.twice_moment += 2LL * c + 1;\n        for (int d = 0;\
    \ d < 4; ++d) {\n          int u = r + detail::dr[d], v = c + detail::dc[d];\n\
    \          if (u >= 0 && u < h && v >= 0 && v < w && id[u * w + v] < 0 && b[u][v]\
    \ == b[r][c]) {\n            id[u * w + v] = k;\n            q.push_back(u * w\
    \ + v);\n          }\n        }\n      }\n    }\n  }\n  for (int p = 0; p < h\
    \ * w; ++p) {\n    int k = id[p];\n    if (k < 0) {\n      continue;\n    }\n\
    \    int par = p / w + 1 == h ? -1 : id[p + w];\n    if (par == k || (p / w +\
    \ 1 < h && par < 0)) {\n      continue;\n    }\n    auto &t = z.pieces[k];\n \
    \   if (t.parent != -2 && t.parent != par) {\n      throw std::invalid_argument(\"\
    multiple supports\");\n    }\n    t.parent = par;\n    t.lo = std::min(t.lo, p\
    \ % w);\n    t.hi = std::max(t.hi, p % w + 1);\n  }\n  std::vector<int> degree(z.pieces.size()),\
    \ q;\n  int roots = 0;\n  for (auto &t : z.pieces) {\n    if (t.parent == -2)\
    \ {\n      throw std::invalid_argument(\"floating\");\n    }\n    if (t.parent\
    \ < 0) {\n      ++roots;\n    } else {\n      ++degree[t.parent];\n    }\n  }\n\
    \  if (!degree.empty() && roots != 1) {\n    throw std::invalid_argument(\"support\
    \ tree\");\n  }\n  for (int i = 0; i < int(degree.size()); ++i) {\n    if (!degree[i])\
    \ {\n      q.push_back(i);\n    }\n  }\n  for (std::size_t i = 0; i < q.size();\
    \ ++i) {\n    auto &t = z.pieces[q[i]];\n    t.stable = 2LL * t.lo * t.mass <\
    \ t.twice_moment && t.twice_moment < 2LL * t.hi * t.mass;\n    z.stable &= t.stable;\n\
    \    if (t.parent >= 0) {\n      auto &v = z.pieces[t.parent];\n      v.mass +=\
    \ t.mass;\n      v.twice_moment += t.twice_moment;\n      if (!--degree[t.parent])\
    \ {\n        q.push_back(t.parent);\n      }\n    }\n  }\n  if (q.size() != degree.size())\
    \ {\n    throw std::invalid_argument(\"cycle\");\n  }\n  return z;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StackedPieceMassAudit.hpp
  requiredBy:
  - tests/sequence_grid2_45.cpp
  - tests/sequence_grid2_45_samples.cpp
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StackedPieceMassAudit.hpp
layout: document
title: "\u6A39\u72B6\u306B\u7A4D\u3093\u3060\u30D4\u30FC\u30B9\u306E\u7D2F\u7A4D\u91CD\
  \u5FC3\u304C\u652F\u6301\u7AEF\u306E\u5185\u5074\u304B\u3092\u691C\u7B97\u3059\u308B"
---

同記号の四連結成分を一つの等密度格子ピースとする。各ピースが地面か単一の親に支えられる盤で、各部分木の水平重心が支持幅の厳密な内側にあるか求める。

## API

`stacked_piece_mass_audit(board)`。空きはドット。ゲームの離散モデルであって現実の構造解析ではない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StackedPieceMassAudit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("AA");auto z=stacked_piece_mass_audit(b);assert(z.stable&&z.pieces[0].mass==2);
}
~~~
{% endraw %}

## 正当性

ピースごとに下方接触の左右端を記録し、葉から親へ質量とモーメントを加算する。重心を除算せず、左右端×2倍質量との厳密不等式で判定する。

## 計算量・制約

セル数 $V$ に対し時間・空間 $O(V)$。
