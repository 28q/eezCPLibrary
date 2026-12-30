---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_06.cpp
    title: tests/sequence_grid2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_06_samples.cpp
    title: tests/sequence_grid2_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrbitingRainClouds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrbitingRainClouds.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrbitingRainClouds.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrbitingRainClouds.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrbitingRainClouds.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct RainCloudState {\n  std::vector<std::vector<std::int64_t>> water;\n\
    \  std::vector<Cell> clouds;\n};\ninline RainCloudState\norbiting_rain_clouds(const\
    \ Matrix &a, std::vector<Cell> clouds,\n                     const std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> &moves) {\n  auto [h, w] = detail::shape(a);\n  if (!h || !w)\
    \ {\n    throw std::invalid_argument(\"empty\");\n  }\n  RainCloudState result;\n\
    \  auto &water = result.water;\n  for (const auto &row : a) {\n    for (auto x\
    \ : row) {\n      if (x < 0) {\n        throw std::invalid_argument(\"water\"\
    );\n      }\n    }\n    water.emplace_back(row.begin(), row.end());\n  }\n  std::vector<char>\
    \ flag(h * w);\n  for (auto [r, c] : clouds) {\n    if (r < 0 || r >= h || c <\
    \ 0 || c >= w || flag[r * w + c]) {\n      throw std::invalid_argument(\"cloud\"\
    );\n    }\n    flag[r * w + c] = 1;\n  }\n  auto add = [&](int r, int c, int k)\
    \ {\n    if (water[r][c] > std::numeric_limits<std::int64_t>::max() - k) {\n \
    \     throw std::overflow_error(\"water\");\n    }\n    water[r][c] += k;\n  };\n\
    \  auto shifted = [](int p, std::int64_t d, int n) {\n    return static_cast<int>((p\
    \ + (d % n) + n) % n);\n  };\n  for (auto [dy, dx] : moves) {\n    std::fill(flag.begin(),\
    \ flag.end(), 0);\n    for (Cell &p : clouds) {\n      p = {shifted(p.r, dy, h),\
    \ shifted(p.c, dx, w)};\n      flag[p.r * w + p.c] = 1;\n      add(p.r, p.c, 1);\n\
    \    }\n    for (auto [i, j] : clouds) {\n      int k = 0;\n      for (int r :\
    \ {i - 1, i + 1}) {\n        for (int c : {j - 1, j + 1}) {\n          k += r\
    \ >= 0 && r < h && c >= 0 && c < w && water[r][c] > 0;\n        }\n      }\n \
    \     add(i, j, k);\n    }\n    clouds.clear();\n    for (int i = 0; i < h; ++i)\
    \ {\n      for (int j = 0; j < w; ++j) {\n        if (!flag[i * w + j] && water[i][j]\
    \ >= 2) {\n          water[i][j] -= 2;\n          clouds.push_back({i, j});\n\
    \        }\n      }\n    }\n  }\n  result.clouds = std::move(clouds);\n  return\
    \ result;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrbitingRainClouds.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  - tests/sequence_grid2_06_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrbitingRainClouds.hpp
layout: document
title: "\u30C8\u30FC\u30E9\u30B9\u4E0A\u306E\u5E73\u884C\u79FB\u52D5\u3059\u308B\u70B9\
  \u96C6\u5408\u306E\u52A0\u7B97\u30FB\u5BFE\u89D2\u8FD1\u508D\u52A0\u7B97\u30FB\u518D\
  \u914D\u7F6E"
---

水量盤と初期雲と移動指示に対し、雲をトーラス上で一斉平行移動し、雨を1加える。着地点は盤内の水を含む対角隣接セル数の分だけさらに増やす。その時着地していない水量2以上のセルは水2を使って次の雲になる。最終状態を求める。

## API

`orbiting_rain_clouds(a,clouds,moves)`。初期水量は非負32ビット。cloudsは重複不可、movesは符号付き64ビットの行・列変位。移動だけが盤端をまたぎ、複製では盤端をまたがない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrbitingRainClouds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=orbiting_rain_clouds({{0,0},{0,0}},{{0,0}},{{0,1}});
    assert(r.water[0][1]==1&&r.clouds.empty());
}
~~~
{% endraw %}

## 正当性

ずらした雲をマークして雨の1を先に全て加える。複製を行うセルは既に雨で正なので、複製中に水の有無は変わらない。最後に着地点以外だけを見て2を消費すれば、同時更新の規則と一致する。

## 計算量・制約

$N=HW$、指示 $T$ 個で時間 $O(N+TN)$、領域 $O(N)$。結果が64ビット整数に収まる範囲。
