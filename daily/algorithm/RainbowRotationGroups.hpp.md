---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_24.cpp
    title: tests/sequence_grid2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_24_samples.cpp
    title: tests/sequence_grid2_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RainbowRotationGroups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainbowRotationGroups.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RainbowRotationGroups.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RainbowRotationGroups.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainbowRotationGroups.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::pair<std::int64_t, Matrix> rainbow_rotation_groups(Matrix\
    \ a) {\n  auto [h, w] = detail::shape(a);\n  if (h != w || h > 128) {\n    throw\
    \ std::invalid_argument(\"square side <=128\");\n  }\n  int n = h, N = n * n;\n\
    \  for (auto &row : a) {\n    for (auto v : row) {\n      if (v < -2) {\n    \
    \    throw std::invalid_argument(\"block\");\n      }\n    }\n  }\n  std::int64_t\
    \ score = 0;\n  auto gravity = [&]() {\n    for (int c = 0; c < n; ++c) {\n  \
    \    int dst = n - 1;\n      for (int r = n - 1; r >= 0; --r) {\n        if (a[r][c]\
    \ == -1) {\n          dst = r - 1;\n          continue;\n        }\n        if\
    \ (a[r][c] >= 0) {\n          auto v = a[r][c];\n          a[r][c] = -2;\n   \
    \       a[dst--][c] = v;\n        }\n      }\n    }\n  };\n  while (true) {\n\
    \    std::vector<int> seen(N, -1), done(N), best;\n    std::array<int, 3> key{1,\
    \ -1, -1};\n    for (int s = 0; s < N; ++s) {\n      int color = a[s / n][s %\
    \ n];\n      if (color <= 0 || done[s]) {\n        continue;\n      }\n      std::vector<int>\
    \ q{s};\n      seen[s] = s;\n      int rain = 0, first = s;\n      for (std::size_t\
    \ z = 0; z < q.size(); ++z) {\n        int i = q[z];\n        if (a[i / n][i %\
    \ n] == 0) {\n          ++rain;\n        } else {\n          done[i] = 1;\n  \
    \        first = std::min(first, i);\n        }\n        for (int d = 0; d < 4;\
    \ ++d) {\n          int y = i / n + detail::dr[d], x = i % n + detail::dc[d];\n\
    \          if (y < 0 || y >= n || x < 0 || x >= n) {\n            continue;\n\
    \          }\n          int j = y * n + x, v = a[y][x];\n          if ((v == color\
    \ || v == 0) && seen[j] != s) {\n            seen[j] = s;\n            q.push_back(j);\n\
    \          }\n        }\n      }\n      std::array<int, 3> curr{int(q.size()),\
    \ rain, first};\n      if (q.size() >= 2 && curr > key) {\n        key = curr;\n\
    \        best = std::move(q);\n      }\n    }\n    if (best.empty()) {\n     \
    \ break;\n    }\n    score += std::int64_t(best.size()) * int(best.size());\n\
    \    for (int v : best) {\n      a[v / n][v % n] = -2;\n    }\n    gravity();\n\
    \    Matrix b(n, std::vector<std::int32_t>(n));\n    for (int r = 0; r < n; ++r)\
    \ {\n      for (int c = 0; c < n; ++c) {\n        b[n - 1 - c][r] = a[r][c];\n\
    \      }\n    }\n    a.swap(b);\n    gravity();\n  }\n  return {score, std::move(a)};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RainbowRotationGroups.hpp
  requiredBy:
  - tests/sequence_grid2_24.cpp
  - tests/sequence_grid2_24_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RainbowRotationGroups.hpp
layout: document
title: "\u5171\u901A\u30E9\u30D9\u30EB\u3092\u8A31\u3059\u6700\u5927\u540C\u5024\u6210\
  \u5206\u306E\u524A\u9664\u30FB\u5217\u5727\u7E2E\u30FB\u5168\u4F53\u56DE\u8EE2"
---

有色・虹色・固定障害・空きの正方盤で、同色と虹色からなる最大の四近傍群を一つ選んで消す。落下、反時計回り90度回転、落下を続け、得点と最終盤面を求める。

## API

`rainbow_rotation_groups(board)`。−2は空き、−1は固定障害、0は虹色、正が色。2個以上の群のみ。大きさ、虹色数、基準セルの行・列の順に大きい候補を優先する。基準セルは通常色のうち行優先で最小のもの。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RainbowRotationGroups.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [s,b]=rainbow_rotation_groups({{1,0},{-1,2}}); assert(s==4 && b.size()==2);
}
~~~
{% endraw %}

## 正当性

各色に対する連結成分として候補群を探索する。虹色は別色の候補でも使えるが、通常色マスの属する同色成分は一意なので一度だけ起点にすればよい。最優先群を消し、障害で区切った各列を安定に下詰めし、回転後も同じ落下を行う。

## 計算量・制約

$S=N^2$、最大で $S/2$ 回の削除。各探索では最悪 $O(S^2)$、全体の上界 $O(S^3)$、空間 $O(S)$。
