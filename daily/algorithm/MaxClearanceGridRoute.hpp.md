---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_05.cpp
    title: tests/sequence_grid2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_05_samples.cpp
    title: tests/sequence_grid2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaxClearanceGridRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxClearanceGridRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaxClearanceGridRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxClearanceGridRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxClearanceGridRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ClearanceRoute {\n  int clearance;\n  std::vector<Cell> path;\n};\n\
    inline ClearanceRoute max_clearance_grid_route(const Bits &g) {\n  auto [h, w]\
    \ = detail::bits(g);\n  int n = h * w;\n  std::vector<int> danger(n, -1);\n  std::queue<int>\
    \ q;\n  auto each = [&](int v, auto &&f) {\n    for (int k = 0; k < 4; ++k) {\n\
    \      int r = v / w + detail::dr[k], c = v % w + detail::dc[k];\n      if (r\
    \ >= 0 && r < h && c >= 0 && c < w) {\n        f(r * w + c);\n      }\n    }\n\
    \  };\n  for (int v = 0; v < n; ++v) {\n    if (g[v / w][v % w] == '1') {\n  \
    \    danger[v] = 0;\n      q.push(v);\n    }\n  }\n  if (q.empty()) {\n    throw\
    \ std::invalid_argument(\"no danger cells\");\n  }\n  while (!q.empty()) {\n \
    \   int v = q.front();\n    q.pop();\n    each(v, [&](int u) {\n      if (danger[u]\
    \ < 0) {\n        danger[u] = danger[v] + 1;\n        q.push(u);\n      }\n  \
    \  });\n  }\n  std::vector<int> best(n, -1);\n  std::priority_queue<std::pair<int,\
    \ int>> active;\n  best[0] = danger[0];\n  active.push({best[0], 0});\n  while\
    \ (!active.empty()) {\n    auto [val, v] = active.top();\n    active.pop();\n\
    \    if (val != best[v]) {\n      continue;\n    }\n    if (v == n - 1) {\n  \
    \    break;\n    }\n    each(v, [&](int u) {\n      int k = std::min(val, danger[u]);\n\
    \      if (k > best[u]) {\n        best[u] = k;\n        active.push({k, u});\n\
    \      }\n    });\n  }\n  std::vector<int> parent(n, -1);\n  q.push(0);\n  parent[0]\
    \ = 0;\n  while (parent[n - 1] < 0) {\n    int v = q.front();\n    q.pop();\n\
    \    each(v, [&](int u) {\n      if (parent[u] < 0 && danger[u] >= best[n - 1])\
    \ {\n        parent[u] = v;\n        q.push(u);\n      }\n    });\n  }\n  ClearanceRoute\
    \ out{best[n - 1], {}};\n  for (int v = n - 1;; v = parent[v]) {\n    out.path.push_back({v\
    \ / w, v % w});\n    if (!v) {\n      break;\n    }\n  }\n  std::reverse(out.path.begin(),\
    \ out.path.end());\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaxClearanceGridRoute.hpp
  requiredBy:
  - tests/sequence_grid2_05_samples.cpp
  - tests/sequence_grid2_05.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaxClearanceGridRoute.hpp
layout: document
title: "\u6307\u5B9A\u70B9\u96C6\u5408\u304B\u3089\u306E\u6700\u5C0F\u8DDD\u96E2\u3092\
  \u6700\u5927\u5316\u3059\u308B\u683C\u5B50\u7D4C\u8DEF"
---

危険地点をマークした長方形で、左上から右下まで歩く。経路上から最寄り危険地点までのマンハッタン距離の最小値を最大にし、それを満たす最短の経路を一つ求める。

## API

`max_clearance_grid_route(g)`。危険地点は1で少なくとも一つ。危険地点上を通ってもよい。開始・終了を経路に含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaxClearanceGridRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=max_clearance_grid_route({"001","000","000"});
    assert(a.clearance==2&&a.path.size()==5);
}
~~~
{% endraw %}

## 正当性

全危険地点から同時にBFSし、各セルの安全距離を得る。安全距離の大きい順に到達可能なボトルネック値を更新すると、右下を取り出した時の値が最適。最後にこの値以上のセルのみでもう一度BFSし、最短長の証拠経路を復元する。

## 計算量・制約

$N=HW$ として時間 $O(N\log N)$、領域 $O(N)$。
