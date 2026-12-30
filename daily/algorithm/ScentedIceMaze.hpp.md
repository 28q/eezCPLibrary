---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_15.cpp
    title: tests/sequence_grid2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_15_samples.cpp
    title: tests/sequence_grid2_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScentedIceMaze.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScentedIceMaze.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ScentedIceMaze.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ScentedIceMaze.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScentedIceMaze.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<int> scented_ice_maze(const Matrix &a) {\n  auto [h,\
    \ w] = detail::shape(a);\n  if (!h || !w || a[0][0] != 1 || a.back().back() !=\
    \ 1 ||\n      std::int64_t(h) * w > (std::numeric_limits<int>::max() - 1) / 10)\
    \ {\n    throw std::invalid_argument(\"endpoints/size\");\n  }\n  for (auto const\
    \ &row : a) {\n    for (int x : row) {\n      if (x < 0 || x > 4) {\n        throw\
    \ std::invalid_argument(\"floor\");\n      }\n    }\n  }\n  int n = h * w, s =\
    \ 4;\n  std::vector<int> dist(n * 10, -1), q{s};\n  dist[s] = 0;\n  for (std::size_t\
    \ i = 0; i < q.size(); ++i) {\n    int state = q[i], v = state / 10, smell = state\
    \ % 10 / 5, dir = state % 5;\n    if (v == n - 1) {\n      return dist[state];\n\
    \    }\n    auto dest = [&](int d) {\n      int r = v / w + detail::dr[d], c =\
    \ v % w + detail::dc[d];\n      if (r < 0 || r >= h || c < 0 || c >= w || a[r][c]\
    \ == 0 || (a[r][c] == 3 && !smell)) {\n        return -1;\n      }\n      return\
    \ r * w + c;\n    };\n    bool forced = dir != 4 && dest(dir) >= 0;\n    for (int\
    \ d = 0; d < 4; ++d) {\n      if (forced && d != dir) {\n        continue;\n \
    \     }\n      int u = dest(d);\n      if (u < 0) {\n        continue;\n     \
    \ }\n      int type = a[u / w][u % w], aroma = type == 4 ? 0 : type == 2 ? 1 :\
    \ smell;\n      int t = 10 * u + 5 * aroma + (type == 4 ? d : 4);\n      if (dist[t]\
    \ < 0) {\n        dist[t] = dist[state] + 1;\n        q.push_back(t);\n      }\n\
    \    }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ScentedIceMaze.hpp
  requiredBy:
  - tests/sequence_grid2_15.cpp
  - tests/sequence_grid2_15_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScentedIceMaze.hpp
layout: document
title: "\u72B6\u614B\u30D3\u30C3\u30C8\u306E\u4ED8\u4E0E\u30FB\u89E3\u9664\u30FB\u9032\
  \u5165\u6761\u4EF6\u3068\u65B9\u5411\u5236\u7D04\u4ED8\u304D\u683C\u5B50\u6700\u77ED\
  \u8DEF"
---

各セル属性は進入禁止 (0)、無条件進入可 (1)、状態ビットの設定 (2)、状態ビットが 1 の場合に進入可 (3)、状態ビットの解除と直進制約 (4) の5種類。左上から右下へ移動し、直進制約セルでは到着方向に進める限り直進する。 移動辺数の最小値を求める。到達不能なら空。

## API

`scented_ice_maze(a)`。開始・終了は普通床。氷上で直進不能なら、その同じ位置から別の向きに進める（停止のための追加1歩は不要）。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ScentedIceMaze.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(scented_ice_maze({{1,2,3,1}})==3);
    assert(!scented_ice_maze({{1,2,4,3,1}}));
}
~~~
{% endraw %}

## 正当性

セルに香りの有無と、氷上の強制方向を足した有限状態を使う。普通床に入れば強制方向を解除し、氷床で直進先に入れないときだけ方向を選び直す。全遷移は1歩なのでBFSの初回到着距離が最短である。

## 計算量・制約

時間・領域 $O(HW)$。状態数は高々10倍。
