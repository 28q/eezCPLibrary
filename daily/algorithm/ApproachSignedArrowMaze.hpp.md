---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_48.cpp
    title: tests/sequence_grid2_48.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_48_samples.cpp
    title: tests/sequence_grid2_48_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ApproachSignedArrowMaze.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ApproachSignedArrowMaze.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ApproachSignedArrowMaze.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ApproachSignedArrowMaze.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ApproachSignedArrowMaze.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\n\
    namespace eez::daily::board {\nusing ArrowSigns = std::array<unsigned, 4>;\ninline\
    \ std::optional<std::vector<Cell>>\napproach_signed_arrow_maze(const std::vector<std::vector<ArrowSigns>>\
    \ &a, Cell s, int f, Cell g) {\n  auto [h, w] = detail::shape(a);\n  if (std::int64_t(h)\
    \ * w > std::numeric_limits<int>::max() / 4) {\n    throw std::length_error(\"\
    state index\");\n  }\n  auto ok = [&](Cell p) { return p.r >= 0 && p.r < h &&\
    \ p.c >= 0 && p.c < w; };\n  if (!ok(s) || !ok(g) || f < 0 || f > 3) {\n    throw\
    \ std::invalid_argument(\"endpoint/heading\");\n  }\n  for (auto &r : a) {\n \
    \   for (auto &v : r) {\n      for (auto b : v) {\n        if (b > 7) {\n    \
    \      throw std::invalid_argument(\"mask\");\n        }\n      }\n    }\n  }\n\
    \  auto step = [](Cell p, int d) { return Cell{p.r + detail::dr[d], p.c + detail::dc[d]};\
    \ };\n  auto p = step(s, f);\n  if (!ok(p)) {\n    return {};\n  }\n  int st =\
    \ 4 * (p.r * w + p.c) + f;\n  std::vector<int> par(4 * h * w, -2), q{st};\n  par[st]\
    \ = -1;\n  for (std::size_t i = 0; i < q.size(); ++i) {\n    int z = q[i], d =\
    \ z % 4;\n    Cell c{z / 4 / w, z / 4 % w};\n    if (c == g) {\n      std::vector<Cell>\
    \ v;\n      for (int u = z; u >= 0; u = par[u]) {\n        v.push_back({u / 4\
    \ / w, u / 4 % w});\n      }\n      v.push_back(s);\n      std::reverse(v.begin(),\
    \ v.end());\n      return v;\n    }\n    for (int t = 0; t < 3; ++t) {\n     \
    \ if (a[c.r][c.c][d] >> t & 1U) {\n        int k = (d + t + 3) % 4;\n        auto\
    \ b = step(c, k);\n        if (ok(b)) {\n          int j = 4 * (b.r * w + b.c)\
    \ + k;\n          if (par[j] == -2) {\n            par[j] = z;\n            q.push_back(j);\n\
    \          }\n        }\n      }\n    }\n  }\n  return {};\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ApproachSignedArrowMaze.hpp
  requiredBy:
  - tests/sequence_grid2_48.cpp
  - tests/sequence_grid2_48_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ApproachSignedArrowMaze.hpp
layout: document
title: "\u9032\u5165\u65B9\u5411\u5225\u306E\u77E2\u5370\u306B\u5F93\u3046\u4EA4\u5DEE\
  \u70B9\u8FF7\u8DEF\u306E\u6700\u77ED\u7D4C\u8DEF\u3092\u5FA9\u5143\u3059\u308B"
---

各交差点には進入方位ごとに左折・直進・右折の許可集合がある。入口で指定された方位へ必ず一歩進んでから、出口に到達する最短交差点列を求める。

## API

`approach_signed_arrow_maze(signs,start,heading,goal)`。方位0,1,2,3=北東南西。マスク1,2,4=左直右。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ApproachSignedArrowMaze.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::vector<ArrowSigns>>a(1,std::vector<ArrowSigns>(2));assert(approach_signed_arrow_maze(a,{0,0},1,{0,1})->size()==2);
}
~~~
{% endraw %}

## 正当性

入口からの最初の一歩を別にする。以後は交差点と到着方位で次の候補が確定し、一歩の費用が一定なのでこの4層のグラフを幅優先探索して親を逆にたどる。

## 計算量・制約

時間・空間 $O(HW)$。
