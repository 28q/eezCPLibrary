---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_06.cpp
    title: tests/sequence_grid_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExamSeatingLayout.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExamSeatingLayout.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExamSeatingLayout.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExamSeatingLayout.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../graph/MaxFlow.hpp\"\
    \nnamespace eez::daily::board {\nstruct ExamSeating {\n    std::uint64_t profit;\n\
    \    std::vector<Cell> chosen;\n};\n// No adjacent horizontal or diagonal selected\
    \ seats; immediate vertical neighbours are allowed.\ninline ExamSeating exam_seating_layout(const\
    \ Bits &usable,\n                                       const std::vector<std::vector<std::uint32_t>>\
    \ &weight = {}) {\n    auto [h, w] = detail::bits(usable);\n    if (!weight.empty()\
    \ && detail::shape(weight) != detail::Shape{h, w})\n        throw std::invalid_argument(\"\
    seat weights shape\");\n    int n = h * w;\n    if (n > INT32_MAX - 2)\n     \
    \   throw std::length_error(\"seat flow node limit\");\n    auto val = [&](int\
    \ r, int c) -> std::int64_t { return weight.empty() ? 1 : weight[r][c]; };\n \
    \   std::int64_t total = 0;\n    for (int i = 0; i < h; ++i)\n        for (int\
    \ j = 0; j < w; ++j)\n            if (usable[i][j] == '1')\n                total\
    \ += val(i, j);\n    eez::daily::MaxFlow g(n + 2);\n    int s = n, t = n + 1;\n\
    \    for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w; ++j)\n      \
    \      if (usable[i][j] == '1') {\n                int x = i * w + j;\n      \
    \          if (j & 1) {\n                    g.add_edge(x, t, val(i, j));\n  \
    \                  continue;\n                }\n                g.add_edge(s,\
    \ x, val(i, j));\n                for (int di = -1; di <= 1; ++di)\n         \
    \           for (int dj : {-1, 1}) {\n                        int r = i + di,\
    \ c = j + dj;\n                        if (r >= 0 && r < h && c >= 0 && c < w\
    \ && usable[r][c] == '1')\n                            g.add_edge(x, r * w + c,\
    \ total + 1);\n                    }\n            }\n    auto cut = g.flow(s,\
    \ t, total);\n    auto side = g.min_cut(s);\n    ExamSeating out{static_cast<std::uint64_t>(total\
    \ - cut), {}};\n    for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w;\
    \ ++j)\n            if (usable[i][j] == '1' && bool(side[i * w + j]) != bool(j\
    \ & 1))\n                out.chosen.push_back({i, j});\n    return out;\n}\n}\
    \ // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/ExamSeatingLayout.hpp
  requiredBy:
  - tests/sequence_grid_06.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExamSeatingLayout.hpp
layout: document
title: "\u6A2A\u30FB\u659C\u3081\u96A3\u63A5\u3092\u7981\u6B62\u3059\u308B\u683C\u5B50\
  \u6700\u5927\u91CD\u307F\u72EC\u7ACB\u96C6\u5408"
---

使える座席と席別の非負価値に対し、真横または斜め隣に同時着席しない制約で価値合計が最大の座席集合を求める。縦に隣り合うことは許す。

## API

`exam_seating_layout(usable,weight={})`（名前空間 `eez::daily::board`）

`usable` は `1` が座れる席。`ExamSeating{profit,chosen}` が最大値と座標。費用省略時は最大人数。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExamSeatingLayout.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=exam_seating_layout({"11","11"});
    assert(p.profit==2 && p.chosen.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

二席間の競合は必ず偶数列・奇数列の間なので二部グラフになる。独立集合の補集合は頂点被覆であり、重み付き被覆は頂点から端点への容量を価値、競合辺の容量を全価値超とする最小カットで求められる。被覆の反対側を選んだ席として返す。

## 計算量と契約

座席セル数 $N=HW$。一般容量の Dinic で最悪時間 $O(N^3)$、空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
