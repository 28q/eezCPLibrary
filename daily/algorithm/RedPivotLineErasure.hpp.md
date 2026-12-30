---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_26.cpp
    title: tests/sequence_grid2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26_samples.cpp
    title: tests/sequence_grid2_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RedPivotLineErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RedPivotLineErasure.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RedPivotLineErasure.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RedPivotLineErasure.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RedPivotLineErasure.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct PivotLineMove {\n  bool row;\n  Cell at;\n};\nstruct RedPivotErasure\
    \ {\n  std::int64_t white;\n  std::vector<PivotLineMove> moves;\n};\ninline RedPivotErasure\
    \ red_pivot_line_erasure(const Bits &a) {\n  auto [h, w] = detail::shape(a);\n\
    \  if (!h || !w) {\n    return {0, {}};\n  }\n  if (std::int64_t(h) + w > std::numeric_limits<int>::max())\
    \ {\n    throw std::length_error(\"axis count\");\n  }\n  int n = h + w;\n  std::vector<std::vector<int>>\
    \ g(n);\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n\
    \      if (a[r][c] == 'R') {\n        g[r].push_back(h + c);\n        g[h + c].push_back(r);\n\
    \      } else if (a[r][c] != 'B') {\n        throw std::invalid_argument(\"color\"\
    );\n      }\n    }\n  }\n  std::vector<char> used(n);\n  int isoR = 0, isoC =\
    \ 0;\n  std::vector<std::pair<int, int>> roots;\n  for (int s = 0; s < n; ++s)\
    \ {\n    if (g[s].empty()) {\n      if (s < h) {\n        ++isoR;\n      } else\
    \ {\n        ++isoC;\n      }\n      continue;\n    }\n    if (used[s]) {\n  \
    \    continue;\n    }\n    std::vector<int> q{s};\n    used[s] = 1;\n    for (std::size_t\
    \ k = 0; k < q.size(); ++k) {\n      for (int j : g[q[k]]) {\n        if (!used[j])\
    \ {\n          q.push_back(j);\n          used[j] = 1;\n        }\n      }\n \
    \   }\n    roots.push_back({s, g[s][0]});\n  }\n  std::int64_t k = roots.size(),\
    \ rowKeep = (isoR + k) * isoC, colKeep = (isoC + k) * isoR;\n  bool keepRow =\
    \ rowKeep <= colKeep;\n  RedPivotErasure ans{std::int64_t(h) * w - std::min(rowKeep,\
    \ colKeep), {}};\n  std::vector<int> par(n, -1);\n  for (auto [r, c] : roots)\
    \ {\n    int root = keepRow ? r : c;\n    std::vector<int> q{root};\n    par[root]\
    \ = root;\n    for (std::size_t i = 0; i < q.size(); ++i) {\n      for (int j\
    \ : g[q[i]]) {\n        if (par[j] < 0) {\n          par[j] = q[i];\n        \
    \  q.push_back(j);\n        }\n      }\n    }\n    for (int i = int(q.size())\
    \ - 1; i > 0; --i) {\n      int u = q[i], v = par[u];\n      ans.moves.push_back({u\
    \ < h, Cell{std::min(u, v), std::max(u, v) - h}});\n    }\n  }\n  return ans;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RedPivotLineErasure.hpp
  requiredBy:
  - tests/sequence_grid2_26.cpp
  - tests/sequence_grid2_26_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RedPivotLineErasure.hpp
layout: document
title: "\u6B8B\u5B58\u6307\u5B9A\u30E9\u30D9\u30EB\u306E\u30BB\u30EB\u3092\u4F7F\u3063\
  \u305F\u884C\u30FB\u5217\u5168\u4F53\u524A\u9664\u306B\u3088\u308B\u6700\u5927\u524A\
  \u9664\u9762\u7A4D"
---

赤または青のマスから始め、残った赤マスを選んでその行全体か列全体を白にできる。最終的な白マス数を最大化する操作列を求める。

## API

`red_pivot_line_erasure(board)`。赤R・青B。`row` がtrueなら支点の行を消す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RedPivotLineErasure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=red_pivot_line_erasure({"RB","BB"}); assert(v.white==2 && v.moves.size()==1);
}
~~~
{% endraw %}

## 正当性

赤マスを行頂点と列頂点を結ぶ辺とみる。一つの連結成分で最後の一頂点は消せず、逆に全域木の葉から消せば他の全頂点を消せる。各成分の最後を行か列かで振り分けると、残った行数と列数の積はその振り分け数に関する凹二次式。最小はいずれかの端点なので、全成分で同じ側を残す二択だけを比較する。

## 計算量・制約

$S=HW$、赤マス数 $E$ として時間 $O(S+H+W)$、空間 $O(H+W+E)$。
