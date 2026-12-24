---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_07.cpp
    title: tests/sequence_grid_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WallBlockedBishopPlacement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WallBlockedBishopPlacement.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WallBlockedBishopPlacement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WallBlockedBishopPlacement.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../graph/BipartiteMatching.hpp\"\
    \nnamespace eez::daily::board {\n// Place as many bishops as possible. A forbidden\
    \ (#) cell stops a diagonal ray.\ninline std::vector<Cell> wall_blocked_bishop_placement(const\
    \ Bits &field) {\n    auto [h, w] = detail::shape(field);\n    std::vector<int>\
    \ a(h * w, -1), b(h * w, -1);\n    int na = 0, nb = 0;\n    std::vector<Cell>\
    \ cell;\n    std::vector<std::pair<int, int>> e;\n    for (int i = 0; i < h; ++i)\n\
    \        for (int j = 0; j < w; ++j) {\n            if (field[i][j] == '#')\n\
    \                continue;\n            if (field[i][j] != '.')\n            \
    \    throw std::invalid_argument(\"bishop board syntax\");\n            int k\
    \ = i * w + j;\n            a[k] = i && j && a[k - w - 1] >= 0 ? a[k - w - 1]\
    \ : na++;\n            b[k] = i && j + 1 < w && b[k - w + 1] >= 0 ? b[k - w +\
    \ 1] : nb++;\n            e.emplace_back(a[k], b[k]);\n            cell.push_back({i,\
    \ j});\n        }\n    auto m = eez::daily::bipartite_matching(na, nb, e);\n \
    \   std::vector<Cell> out;\n    for (int x : m.edge_ids)\n        out.push_back(cell[x]);\n\
    \    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/algorithm/WallBlockedBishopPlacement.hpp
  requiredBy:
  - tests/sequence_grid_07.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WallBlockedBishopPlacement.hpp
layout: document
title: "\u906E\u308B\u58C1\u306E\u3042\u308B\u76E4\u9762\u306B\u30D3\u30B7\u30E7\u30C3\
  \u30D7\u3092\u6700\u5927\u914D\u7F6E\u3059\u308B"
---

床と壁の盤面に対し、二つの駒が壁のない同じ斜線上に来ないよう、床に置けるビショップの最大個数と配置を求める。

## API

`wall_blocked_bishop_placement(field)`（名前空間 `eez::daily::board`）

`.` が置けるセル、`#` は置けず斜線を遮る壁。`vector<Cell>` に最大配置を返す。単に配置禁止で斜線を通過できるルールとは異なる。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WallBlockedBishopPlacement.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=wall_blocked_bishop_placement({".#.","###",".#."});
    assert(v.size()==4);
}
~~~
{% endraw %}

## 判定の根拠

壁で分断された右下がりの斜線区間と左下がりの斜線区間を二部の頂点にする。一つの床セルはそれぞれ一つずつの区間を使う辺。互いに攻撃しないことは選んだどの二辺も端点を共有しないことと同値なので、最大マッチングが解になる。

## 計算量と契約

床セル数 $F$、斜線区間数 $V$ として時間 $O(HW+F\sqrt V)$、空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
