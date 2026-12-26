---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_09.cpp
    title: tests/sequence_grid2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_09_samples.cpp
    title: tests/sequence_grid2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedDoorsForTwo.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedDoorsForTwo.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SharedDoorsForTwo.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedDoorsForTwo.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedDoorsForTwo.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <deque>\n\
    namespace eez::daily::board {\ninline std::optional<int> shared_doors_for_two(const\
    \ Bits &g, Cell a, Cell b) {\n  auto [h, w] = detail::shape(g);\n  if (!h || !w\
    \ ||\n      (std::int64_t(h) + 2) * (std::int64_t(w) + 2) > std::numeric_limits<int>::max()\
    \ - 1) {\n    throw std::invalid_argument(\"size\");\n  }\n  auto ok = [&](Cell\
    \ p) {\n    return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w && g[p.r][p.c] ==\
    \ '.';\n  };\n  if (!ok(a) || !ok(b)) {\n    throw std::invalid_argument(\"start\"\
    );\n  }\n  int H = h + 2, W = w + 2, N = H * W;\n  Bits lab(H, std::string(W,\
    \ '.'));\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n\
    \      char c = g[i][j];\n      if (c != '.' && c != '*' && c != '#') {\n    \
    \    throw std::invalid_argument(\"cell\");\n      }\n      lab[i + 1][j + 1]\
    \ = c;\n    }\n  }\n  auto distances = [&](int s) {\n    std::vector<int> dist(N,\
    \ N);\n    std::vector<char> done(N);\n    std::deque<int> q;\n    q.push_back(s);\n\
    \    dist[s] = 0;\n    while (!q.empty()) {\n      int v = q.front();\n      q.pop_front();\n\
    \      if (done[v]) {\n        continue;\n      }\n      done[v] = 1;\n      for\
    \ (int d = 0; d < 4; ++d) {\n        int i = v / W + detail::dr[d], j = v % W\
    \ + detail::dc[d];\n        if (i < 0 || i >= H || j < 0 || j >= W || lab[i][j]\
    \ == '*') {\n          continue;\n        }\n        int u = i * W + j, cost =\
    \ lab[i][j] == '#';\n        if (dist[u] > dist[v] + cost) {\n          dist[u]\
    \ = dist[v] + cost;\n          if (cost) {\n            q.push_back(u);\n    \
    \      } else {\n            q.push_front(u);\n          }\n        }\n      }\n\
    \    }\n    return dist;\n  };\n  auto x = distances(0), y = distances((a.r +\
    \ 1) * W + a.c + 1),\n       z = distances((b.r + 1) * W + b.c + 1);\n  int best\
    \ = N;\n  for (int v = 0; v < N; ++v) {\n    if (x[v] != N && y[v] != N && z[v]\
    \ != N) {\n      auto used = std::int64_t(x[v]) + y[v] + z[v] - 2 * (lab[v / W][v\
    \ % W] == '#');\n      if (used < best) {\n        best = static_cast<int>(used);\n\
    \      }\n    }\n  }\n  if (best == N) {\n    return std::nullopt;\n  }\n  return\
    \ best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SharedDoorsForTwo.hpp
  requiredBy:
  - tests/sequence_grid2_09.cpp
  - tests/sequence_grid2_09_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedDoorsForTwo.hpp
layout: document
title: "\u4E8C\u4EBA\u304C\u5916\u3078\u51FA\u308B\u305F\u3081\u306B\u4E00\u5EA6\u3060\
  \u3051\u958B\u3051\u308B\u30C9\u30A2\u306E\u6700\u5C11\u6570"
---

壁・廊下・閉じたドアの長方形で、指定した二人の開始セルから盤外に出る。開けたドアは両方の経路で何度でも使える。合計で開けるドアの最少数を求める。

## API

`shared_doors_for_two(g,a,b)`。*は壁、.は空き、#はドア。開始セルは空き。盤の直外はぐるっと一続きの廊下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SharedDoorsForTwo.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(shared_doors_for_two({"**#**","*...*","*****"},{1,1},{1,3})==1);
}
~~~
{% endraw %}

## 正当性

盤外と二人の3点をつなぐ最小の連結部分を考える。木に余計な枝を残す必要がなく、3点への枝が合流するセルが存在する。各起点からドアに入るときだけ1を払う最短路を0–1 BFSで求め、合流セルごとに3距離を足す。合流セルがドアなら三重計上のうち2回分を引く。

## 計算量・制約

時間・領域 $O(HW)$。外枠込みのセル数は int に収まること。
