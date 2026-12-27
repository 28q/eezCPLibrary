---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_37.cpp
    title: tests/sequence_grid2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_37_samples.cpp
    title: tests/sequence_grid2_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneTunnelSavingHistogram.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTunnelSavingHistogram.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OneTunnelSavingHistogram.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTunnelSavingHistogram.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTunnelSavingHistogram.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct TunnelSavings {\n  int ordinary;\n  std::map<int, std::uint64_t> counts;\n\
    };\ninline std::optional<TunnelSavings> one_tunnel_saving_histogram(const std::vector<std::string>\
    \ &a,\n                                                                Cell s,\
    \ Cell t, int k) {\n  auto [h, w] = detail::shape(a);\n  for (auto &r : a) {\n\
    \    if (r.find_first_not_of(\".#\") != std::string::npos) {\n      throw std::invalid_argument(\"\
    tunnel tiles\");\n    }\n  }\n  auto ok = [&](int r, int c) { return r >= 0 &&\
    \ c >= 0 && r < h && c < w && a[r][c] == '.'; };\n  if (!ok(s.r, s.c) || !ok(t.r,\
    \ t.c) || k < 0) {\n    throw std::invalid_argument(\"tunnel parameters\");\n\
    \  }\n  auto bfs = [&](Cell start) {\n    std::vector<int> d(h * w, -1), q{start.r\
    \ * w + start.c};\n    d[q[0]] = 0;\n    for (std::size_t i = 0; i < q.size();\
    \ ++i) {\n      int v = q[i];\n      for (int dir = 0; dir < 4; ++dir) {\n   \
    \     int y = v / w + detail::dr[dir], x = v % w + detail::dc[dir];\n        if\
    \ (ok(y, x) && d[y * w + x] < 0) {\n          d[y * w + x] = d[v] + 1;\n     \
    \     q.push_back(y * w + x);\n        }\n      }\n    }\n    return d;\n  };\n\
    \  auto f = bfs(s), g = bfs(t);\n  int best = f[t.r * w + t.c];\n  if (best <\
    \ 0) {\n    return {};\n  }\n  TunnelSavings z{best, {}};\n  for (int i = 0; i\
    \ < h * w; ++i) {\n    if (f[i] >= 0) {\n      int r = i / w, c = i % w;\n   \
    \   for (int y = std::max(0, r - k); y <= std::min<std::int64_t>(h - 1, std::int64_t(r)\
    \ + k);\n           ++y) {\n        int reach = k - std::abs(y - r);\n       \
    \ for (int x = std::max(0, c - reach);\n             x <= std::min<std::int64_t>(w\
    \ - 1, std::int64_t(c) + reach); ++x) {\n          int v = y * w + x;\n      \
    \    if (g[v] < 0) {\n            continue;\n          }\n          auto time\
    \ = std::int64_t(f[i]) + std::abs(y - r) + std::abs(x - c) + g[v];\n         \
    \ if (time < best) {\n            ++z.counts[int(best - time)];\n          }\n\
    \        }\n      }\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneTunnelSavingHistogram.hpp
  requiredBy:
  - tests/sequence_grid2_37_samples.cpp
  - tests/sequence_grid2_37.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneTunnelSavingHistogram.hpp
layout: document
title: "\u58C1\u629C\u3051\u79FB\u52D5\u3092\u4E00\u56DE\u8A31\u3059\u3068\u77ED\u7E2E\
  \u3055\u308C\u308B\u59CB\u7D42\u30BB\u30EB\u5BFE\u3092\u6642\u9593\u5DEE\u5225\u306B\
  \u6570\u3048\u308B"
---

壁迷路で一度だけ連続K歩以内を壁の有無に関係なく動き、その前後は床上の四近傍だけを進む。各壁抜けの開始・終了床セルの順序対ごとに最短時間を求め、元の道より正に短縮される対を分類する。

## API

`one_tunnel_saving_histogram(board,s,t,k)`。盤は . と #。同じ両端間の抜け方の違いは別に数えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OneTunnelSavingHistogram.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=one_tunnel_saving_histogram({".#.","..."},{0,0},{0,2},2); assert(v && v->ordinary==4 && v->counts.at(2)==1);
}
~~~
{% endraw %}

## 正当性

通常の始点距離と終点距離を別々にBFSする。壁抜けの両端を固定するとその区間の最短はマンハッタン距離であり、二つの通常距離を前後に足すだけで、その対での最短が決まる。

## 計算量・制約

時間 $O(HW\min(H,2K+1)\min(W,2K+1)\log(HW+2))$、空間 $O(HW)$。
