---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_09.cpp
    title: tests/sequence_grid_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BinarySeedFloodDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinarySeedFloodDistance.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinarySeedFloodDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BinarySeedFloodDistance.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\n#include <deque>\n\
    namespace eez::daily::board {\nstruct BinarySeedFlood {\n    int moves;\n    std::vector<int>\
    \ annexed;\n};\ninline BinarySeedFlood binary_seed_flood_distance(const Bits &g,\
    \ Cell p) {\n    auto [h, w] = detail::bits(g);\n    if (p.r < 0 || p.r >= h ||\
    \ p.c < 0 || p.c >= w)\n        throw std::invalid_argument(\"invalid seed\");\n\
    \    int st = p.r * w + p.c;\n    std::deque<std::pair<int, int>> q{{0, st}};\n\
    \    std::vector<int> d(h * w, std::numeric_limits<int>::max());\n    d[st] =\
    \ 0;\n    int last = 0;\n    while (!q.empty()) {\n        auto [x, u] = q.front();\n\
    \        q.pop_front();\n        if (x != d[u])\n            continue;\n     \
    \   last = std::max(last, x);\n        for (int i = 0; i < 4; ++i) {\n       \
    \     int r = u / w + detail::dr[i], c = u % w + detail::dc[i];\n            if\
    \ (r < 0 || r >= h || c < 0 || c >= w)\n                continue;\n          \
    \  bool flip = g[r][c] != g[u / w][u % w];\n            int v = r * w + c;\n \
    \           if (x + flip < d[v]) {\n                d[v] = x + flip;\n       \
    \         if (flip)\n                    q.push_back({x + 1, v});\n          \
    \      else\n                    q.push_front({x, v});\n            }\n      \
    \  }\n    }\n    std::vector<int> hist(last + 1);\n    for (int t : d)\n     \
    \   ++hist[t];\n    return {last, hist};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BinarySeedFloodDistance.hpp
  requiredBy:
  - tests/sequence_grid_09.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BinarySeedFloodDistance.hpp
layout: document
title: "\u56FA\u5B9A\u70B9\u3092\u542B\u3080\u540C\u5024\u9023\u7D50\u6210\u5206\u306E\
  \u53CD\u8EE2\u306B\u3088\u308B\u5168\u76E4\u4E00\u81F4\u306E\u6700\u5C11\u56DE\u6570"
---

二値盤で種を一箇所固定し、その時点で種と同色・四近傍連結な全セルを反対色へ変える。盤全体が一つの成分になる最少手数を求める。

## API

`binary_seed_flood_distance(P,seed)`（名前空間 `eez::daily::board`）

種は盤内。`annexed[t]` は手番 $t$ に初めて種成分に入るセル数で、添字0は初期成分。目標色は指定せず、最後の色に揃えばよい。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BinarySeedFloodDistance.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=binary_seed_flood_distance({"0101"},{0,0}); assert(r.moves==3 && r.annexed[3]==1);
}
~~~
{% endraw %}

## 判定の根拠

同色辺を0、異色辺を1とした最短距離が加入手番に一致する。一手で隣の異色成分を全て取り込み、それより遠い成分には届かない。最大距離が全域加入に必要十分。

## 計算量と契約

時間・領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
