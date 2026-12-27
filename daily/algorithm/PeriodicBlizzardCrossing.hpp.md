---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_36.cpp
    title: tests/sequence_grid2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_36_samples.cpp
    title: tests/sequence_grid2_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicBlizzardCrossing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicBlizzardCrossing.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PeriodicBlizzardCrossing.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicBlizzardCrossing.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicBlizzardCrossing.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <numeric>\n\
    #include <string_view>\nnamespace eez::daily::board {\ninline std::optional<std::uint64_t>\
    \ periodic_blizzard_crossing(const std::vector<std::string> &a,\n            \
    \                                                   std::uint64_t start = 0,\n\
    \                                                               bool reverse =\
    \ false,\n                                                               std::size_t\
    \ cap = 20000000) {\n  auto [h0, w0] = detail::shape(a);\n  if (h0 < 3 || w0 <\
    \ 3) {\n    throw std::invalid_argument(\"valley shape\");\n  }\n  int h = h0\
    \ - 2, w = w0 - 2;\n  auto hole = [&](int r) {\n    int p = -1;\n    for (int\
    \ c = 0; c < w0; ++c) {\n      if (a[r][c] == '.' && p < 0 && c > 0 && c + 1 <\
    \ w0) {\n        p = c - 1;\n      } else if (a[r][c] != '#') {\n        throw\
    \ std::invalid_argument(\"valley border\");\n      }\n    }\n    if (p < 0) {\n\
    \      throw std::invalid_argument(\"missing hole\");\n    }\n    return p;\n\
    \  };\n  int upper = hole(0), lower = hole(h0 - 1);\n  for (int r = 1; r <= h;\
    \ ++r) {\n    if (a[r][0] != '#' || a[r][w + 1] != '#') {\n      throw std::invalid_argument(\"\
    side wall\");\n    }\n    for (int c = 1; c <= w; ++c) {\n      if (std::string_view(\"\
    .^>v<\").find(a[r][c]) == std::string_view::npos) {\n        throw std::invalid_argument(\"\
    wind\");\n      }\n    }\n  }\n  int n = h * w + 2, period = std::lcm(h, w);\n\
    \  if (std::uint64_t(period) > cap / std::size_t(n)) {\n    throw std::length_error(\"\
    weather phases\");\n  }\n  int top = h * w, bot = top + 1, src = reverse ? bot\
    \ : top, end = reverse ? top : bot;\n  std::vector<bool> vis(std::size_t(period)\
    \ * n);\n  int t = int(start % period);\n  std::vector<int> front{src};\n  vis[std::size_t(t)\
    \ * n + src] = true;\n  std::uint64_t time = start;\n  auto mod = [](std::int64_t\
    \ x, int m) {\n    int r = int(x % m);\n    return r < 0 ? r + m : r;\n  };\n\
    \  while (!front.empty()) {\n    if (time == UINT64_MAX) {\n      throw std::overflow_error(\"\
    arrival time\");\n    }\n    ++time;\n    t = (t + 1) % period;\n    std::vector<int>\
    \ next;\n    for (int v : front) {\n      int r = v == top ? -1 : v == bot ? h\
    \ : v / w, c = v == top ? upper : v == bot ? lower : v % w;\n      for (int d\
    \ = 0; d < 5; ++d) {\n        int y = r + (d < 4 ? detail::dr[d] : 0), x = c +\
    \ (d < 4 ? detail::dc[d] : 0), i;\n        if (y == -1 && x == upper) {\n    \
    \      i = top;\n        } else if (y == h && x == lower) {\n          i = bot;\n\
    \        } else if (y >= 0 && y < h && x >= 0 && x < w) {\n          i = y * w\
    \ + x;\n          if (a[y + 1][1 + mod(std::int64_t(x) - t, w)] == '>' ||\n  \
    \            a[y + 1][1 + mod(std::int64_t(x) + t, w)] == '<' ||\n           \
    \   a[1 + mod(std::int64_t(y) - t, h)][x + 1] == 'v' ||\n              a[1 + mod(std::int64_t(y)\
    \ + t, h)][x + 1] == '^') {\n            continue;\n          }\n        } else\
    \ {\n          continue;\n        }\n        if (i == end) {\n          return\
    \ time;\n        }\n        std::size_t key = std::size_t(t) * n + i;\n      \
    \  if (!vis[key]) {\n          vis[key] = true;\n          next.push_back(i);\n\
    \        }\n      }\n    }\n    front.swap(next);\n  }\n  return {};\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicBlizzardCrossing.hpp
  requiredBy:
  - tests/sequence_grid2_36_samples.cpp
  - tests/sequence_grid2_36.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicBlizzardCrossing.hpp
layout: document
title: "\u5468\u671F\u7684\u306B\u6D41\u308C\u308B\u5439\u96EA\u306E\u8C37\u3092\u5F85\
  \u6A5F\u3082\u4F7F\u3063\u3066\u6700\u901F\u3067\u6A2A\u65AD\u3059\u308B"
---

外周が壁で上辺と下辺に通用口が一つずつある長方形を与える。内部の上下左右の風は毎分一歩進み内壁で周期的に巻き戻る。動いた後の風と重ならず、待機または四近傍移動で反対側へ渡る最短時刻を求める。

## API

`periodic_blizzard_crossing(valley,start_time=0,reverse=false,state_limit=20000000)`。内部に固定壁なし。逆向きにも渡れる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicBlizzardCrossing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=periodic_blizzard_crossing({"#.#","#.#","#.#"}); assert(t==2);
}
~~~
{% endraw %}

## 正当性

横風・縦風の周期の最小公倍数だけで環境が戻る。次の時刻の風の有無を、それぞれの向きについて初期位置へ巻き戻して調べ、(セル,時刻の位相)をBFSする。2つの通用口は常に安全で、待機も辺に含む。

## 計算量・制約

内側の高さ・幅を $H,W$、$P=\mathrm{lcm}(H,W)$ として時間・空間ともに $O(PHW)$。状態上限を超えれば例外。
