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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteMonotoneRectangleRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WhiteMonotoneRectangleRoute.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WhiteMonotoneRectangleRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteMonotoneRectangleRoute.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\n#include <deque>\n\
    namespace eez::daily::board {\nstruct WhiteRouteFlip {\n    Cell first, last;\n\
    };\nstruct WhiteRoutePlan {\n    std::vector<Cell> path;\n    std::vector<WhiteRouteFlip>\
    \ flips;\n};\ninline WhiteRoutePlan white_monotone_rectangle_route(const Bits\
    \ &g) {\n    auto [h, w] = detail::bits(g);\n    detail::positive(h, w);\n   \
    \ std::vector<int> dp(h * w), prev(h * w, -1);\n    dp[0] = g[0][0] == '1';\n\
    \    for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w; ++j) {\n    \
    \        int v = i * w + j;\n            if (!v)\n                continue;\n\
    \            dp[v] = std::numeric_limits<int>::max();\n            for (int u\
    \ : {i ? v - w : -1, j ? v - 1 : -1})\n                if (u >= 0) {\n       \
    \             int cost = dp[u] + (g[u / w][u % w] == '0' && g[i][j] == '1');\n\
    \                    if (cost < dp[v]) {\n                        dp[v] = cost;\n\
    \                        prev[v] = u;\n                    }\n               \
    \ }\n        }\n    WhiteRoutePlan p;\n    for (int v = h * w - 1; v >= 0; v =\
    \ prev[v])\n        p.path.push_back({v / w, v % w});\n    std::reverse(p.path.begin(),\
    \ p.path.end());\n    bool active = false;\n    for (auto x : p.path) {\n    \
    \    if (g[x.r][x.c] == '1') {\n            if (!active)\n                p.flips.push_back({x,\
    \ x});\n            else\n                p.flips.back().last = x;\n         \
    \   active = true;\n        } else\n            active = false;\n    }\n    return\
    \ p;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WhiteMonotoneRectangleRoute.hpp
  requiredBy:
  - tests/sequence_grid_09.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WhiteMonotoneRectangleRoute.hpp
layout: document
title: "\u9577\u65B9\u5F62\u3092\u53CD\u8EE2\u3057\u3066\u767D\u3044\u5358\u8ABF\u8DEF\
  \u3092\u4F5C\u308B\u6700\u5C11\u56DE\u6570"
---

二値盤の長方形を任意に選び全セルを反転する。左上から右下まで白マスだけを右・下に進めるようにする最少操作列を求める。

## API

`white_monotone_rectangle_route(P)`（名前空間 `eez::daily::board`）

`'1'` が黒。両辺正。`path` は両端を含む経路、`flips` の `first,last` は反転矩形の左上・右下（両端を含む）。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WhiteMonotoneRectangleRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=white_monotone_rectangle_route({"011","010","110"}); assert(p.flips.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

固定した単調路と矩形の共通部分は連続区間。黒の連が $k$ 個なら両端を白で延長した境界は $2k$ 箇所で、一回の反転は二境界しか変えられない。各黒連の端点の矩形を反転すれば等号達成。黒連数を最小化する経路をDPする。

## 計算量と契約

時間・領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
