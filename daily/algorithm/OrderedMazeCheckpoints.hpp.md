---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_23.cpp
    title: tests/sequence_grid2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23_samples.cpp
    title: tests/sequence_grid2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMazeCheckpoints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMazeCheckpoints.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedMazeCheckpoints.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMazeCheckpoints.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMazeCheckpoints.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct CheckpointRoute {\n  std::int64_t steps;\n  std::vector<Cell> path;\n\
    };\ninline std::optional<CheckpointRoute> ordered_maze_checkpoints(const Bits\
    \ &a,\n                                                               const std::vector<Cell>\
    \ &points) {\n  auto [h, w] = detail::bits(a);\n  for (auto [r, c] : points) {\n\
    \    if (r < 0 || r >= h || c < 0 || c >= w || a[r][c] != '0') {\n      throw\
    \ std::invalid_argument(\"checkpoint\");\n    }\n  }\n  CheckpointRoute ans{0,\
    \ {}};\n  if (points.empty()) {\n    return ans;\n  }\n  ans.path.push_back(points[0]);\n\
    \  for (std::size_t k = 1; k < points.size(); ++k) {\n    int s = points[k - 1].r\
    \ * w + points[k - 1].c, t = points[k].r * w + points[k].c;\n    if (s == t) {\n\
    \      continue;\n    }\n    std::vector<int> prev(h * w, -1), q{s};\n    prev[s]\
    \ = s;\n    for (std::size_t z = 0; z < q.size() && prev[t] < 0; ++z) {\n    \
    \  int i = q[z];\n      for (int d = 0; d < 4; ++d) {\n        int r = i / w +\
    \ detail::dr[d], c = i % w + detail::dc[d];\n        if (r >= 0 && r < h && c\
    \ >= 0 && c < w && a[r][c] == '0' && prev[r * w + c] < 0) {\n          prev[r\
    \ * w + c] = i;\n          q.push_back(r * w + c);\n        }\n      }\n    }\n\
    \    if (prev[t] < 0) {\n      return std::nullopt;\n    }\n    std::vector<Cell>\
    \ seg;\n    for (int i = t; i != s; i = prev[i]) {\n      seg.push_back({i / w,\
    \ i % w});\n    }\n    if (seg.size() >\n        static_cast<std::size_t>(std::numeric_limits<std::int64_t>::max()\
    \ - ans.steps)) {\n      throw std::overflow_error(\"route length\");\n    }\n\
    \    ans.steps += static_cast<std::int64_t>(seg.size());\n    ans.path.insert(ans.path.end(),\
    \ seg.rbegin(), seg.rend());\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedMazeCheckpoints.hpp
  requiredBy:
  - tests/sequence_grid2_23_samples.cpp
  - tests/sequence_grid2_23.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedMazeCheckpoints.hpp
layout: document
title: "\u58C1\u3092\u907F\u3051\u6307\u5B9A\u3055\u308C\u305F\u9806\u3067\u30C1\u30A7\
  \u30C3\u30AF\u30DD\u30A4\u30F3\u30C8\u3092\u305F\u3069\u308B"
---

壁付き格子と地点列に対し、先頭から出発して各地点に指定順に立ち寄る最小歩数と一つの経路を求める。後の地点を早く通過しても、その時点では訪問扱いしない。

## API

`ordered_maze_checkpoints(wall,points)`。1は壁。空の列や同地点の連続にも対応。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedMazeCheckpoints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=ordered_maze_checkpoints({"00","00"},{{0,0},{1,1},{0,1}}); assert(p && p->steps==3);
}
~~~
{% endraw %}

## 正当性

各チェックポイントを必ず通り、そのたびに次区間の始点が確定する。各区間を独立に最短にしても他の区間の条件は変わらないので、BFS木の経路を連結すればよい。

## 計算量・制約

地点数を $K$、出力長を $L$ とすると時間 $O((K+1)HW+L)$、空間 $O(HW+L)$。
