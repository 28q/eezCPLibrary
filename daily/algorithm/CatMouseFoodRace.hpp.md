---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_27.cpp
    title: tests/sequence_grid2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27_samples.cpp
    title: tests/sequence_grid2_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CatMouseFoodRace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CatMouseFoodRace.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CatMouseFoodRace.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CatMouseFoodRace.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CatMouseFoodRace.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int cat_mouse_food_race(const Bits &b, int cj, int mj) {\n  auto [h,\
    \ w] = detail::shape(b);\n  if (cj < 0 || mj < 0) {\n    throw std::invalid_argument(\"\
    jump\");\n  }\n  std::vector<int> ids(h * w, -1);\n  std::vector<Cell> pos;\n\
    \  int m = -1, c = -1, f = -1;\n  for (int r = 0; r < h; ++r) {\n    for (int\
    \ x = 0; x < w; ++x) {\n      char ch = b[r][x];\n      if (ch == '#') {\n   \
    \     continue;\n      }\n      int id = pos.size();\n      if (ch == 'C' && c\
    \ < 0) {\n        c = id;\n      } else if (ch == 'M' && m < 0) {\n        m =\
    \ id;\n      } else if (ch == 'F' && f < 0) {\n        f = id;\n      } else if\
    \ (ch != '.') {\n        throw std::invalid_argument(\"cell or duplicate\");\n\
    \      }\n      if (id >= 64) {\n        throw std::length_error(\"floor count\"\
    );\n      }\n      ids[r * w + x] = id;\n      pos.push_back({r, x});\n    }\n\
    \  }\n  if (m < 0 || c < 0 || f < 0) {\n    throw std::invalid_argument(\"M,C,F\"\
    );\n  }\n  int n = pos.size();\n  auto moves = [&](int limit) {\n    std::vector<std::vector<int>>\
    \ g(n);\n    for (int i = 0; i < n; ++i) {\n      g[i].push_back(i);\n      for\
    \ (int d = 0; d < 4; ++d) {\n        auto [r, x] = pos[i];\n        for (int k\
    \ = 0; k < limit; ++k) {\n          r += detail::dr[d];\n          x += detail::dc[d];\n\
    \          if (r < 0 || r >= h || x < 0 || x >= w || ids[r * w + x] < 0) {\n \
    \           break;\n          }\n          g[i].push_back(ids[r * w + x]);\n \
    \       }\n      }\n    }\n    return g;\n  };\n  auto mg = moves(mj), cg = moves(cj);\n\
    \  auto id = [&](int i, int j, int t) { return (i * n + j) * 2 + t; };\n  std::vector<int>\
    \ time(2 * n * n, -1), remaining(2 * n * n), q;\n  for (int i = 0; i < n; ++i)\
    \ {\n    for (int j = 0; j < n; ++j) {\n      for (int t = 0; t < 2; ++t) {\n\
    \        int s = id(i, j, t);\n        remaining[s] = cg[j].size();\n        if\
    \ (i == j || j == f) {\n          time[s] = -2;\n        } else if (i == f) {\n\
    \          time[s] = 0;\n          q.push_back(s);\n        }\n      }\n    }\n\
    \  }\n  for (std::size_t z = 0; z < q.size(); ++z) {\n    int s = q[z], i = (s\
    \ / 2) / n, j = (s / 2) % n, t = s % 2;\n    for (int k : (t ? mg[i] : cg[j]))\
    \ {\n      int p = t ? id(k, j, 0) : id(i, k, 1);\n      if (time[p] != -1) {\n\
    \        continue;\n      }\n      if (t || --remaining[p] == 0) {\n        time[p]\
    \ = time[s] + 1;\n        q.push_back(p);\n      }\n    }\n  }\n  return std::max(-1,\
    \ time[id(m, c, 0)]);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CatMouseFoodRace.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CatMouseFoodRace.hpp
layout: document
title: "\u58C1\u8FF7\u8DEF\u306E\u30CD\u30B3\u3068\u30CD\u30BA\u30DF\u3067\u671F\u9650\
  \u5185\u306E\u990C\u5230\u9054\u3092\u5F37\u5236\u3067\u304D\u308B\u304B\u5224\u5B9A\
  \u3059\u308B"
---

ネズミとネコが交互に、壁を越えずに縦横一直線へそれぞれの上限まで移動する。停止も可。ネコに捕まるかネコが先に餌へ着けば敗北。ネズミ先手で、相手のどの応手に対しても餌に着ける最少の総手数を求める。

## API

`cat_mouse_food_race(board,cat_jump,mouse_jump)`。M/C/F各一つ、#は壁。空きマス高々64。制限 L 以内の勝利は結果が0以上L以下のとき。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CatMouseFoodRace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(cat_mouse_food_race({"MC.F"},1,3)==1);
}
~~~
{% endraw %}

## 正当性

状態は双方の位置と手番。ネズミが餌にいる終局を距離0とし逆順に勝ちを伝播する。ネズミ番の前状態は最早の勝ち子一つで成立し、ネコ番は全ての子が勝ちと決まったとき最遅の子に1を足す。距離順のキューで各状態の確定は一度だけ。未確定からはネコが勝ち領域への到達を避け続けられる。

## 計算量・制約

空きマス $V$、一地点の最大合法手数 $J$ として時間 $O(HW+V^2J)$、空間 $O(HW+V^2+VJ)$。
