---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_31.cpp
    title: tests/sequence_grid2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_31_samples.cpp
    title: tests/sequence_grid2_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MutableLandComponentCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MutableLandComponentCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MutableLandComponentCounts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MutableLandComponentCounts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MutableLandComponentCounts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct LandWrite {\n  Cell where;\n  bool land;\n\
    };\ninline std::vector<int> mutable_land_component_counts(const Bits &b,\n   \
    \                                                   const std::vector<LandWrite>\
    \ &writes) {\n  auto [h, w] = detail::bits(b);\n  int n = h * w;\n  if (n > 1000000\
    \ || writes.size() > 1000000) {\n    throw std::length_error(\"history size\"\
    );\n  }\n  int Q = writes.size(), K = 1;\n  while (K < Q + 1) {\n    K *= 2;\n\
    \  }\n  using E = std::pair<int, int>;\n  std::vector<std::vector<E>> seg(2 *\
    \ K);\n  std::vector<int> start(2 * n, -1), land(Q + 1), ans(Q + 1), par(n, -1);\n\
    \  std::vector<bool> on(n);\n  for (int i = 0; i < n; ++i) {\n    on[i] = b[i\
    \ / w][i % w] == '1';\n    land[0] += on[i];\n  }\n  auto edge = [&](int id) {\n\
    \    int i = id / 2;\n    return E{i, i + (id % 2 ? w : 1)};\n  };\n  auto valid\
    \ = [&](int id) {\n    int i = id / 2;\n    return id % 2 ? i / w + 1 < h : i\
    \ % w + 1 < w;\n  };\n  for (int e = 0; e < 2 * n; ++e) {\n    if (valid(e)) {\n\
    \      auto [i, j] = edge(e);\n      if (on[i] && on[j]) {\n        start[e] =\
    \ 0;\n      }\n    }\n  }\n  auto close = [&](int e, int v) {\n    int l = start[e]\
    \ + K, r = v + K;\n    auto p = edge(e);\n    while (l < r) {\n      if (l % 2)\
    \ {\n        seg[l++].push_back(p);\n      }\n      if (r % 2) {\n        seg[--r].push_back(p);\n\
    \      }\n      l /= 2;\n      r /= 2;\n    }\n    start[e] = -1;\n  };\n  for\
    \ (int t = 1; t <= Q; ++t) {\n    auto [p, x] = writes[t - 1];\n    if (p.r <\
    \ 0 || p.c < 0 || p.r >= h || p.c >= w) {\n      throw std::out_of_range(\"land\"\
    );\n    }\n    int i = p.r * w + p.c;\n    land[t] = land[t - 1];\n    if (on[i]\
    \ == x) {\n      continue;\n    }\n    land[t] += x ? 1 : -1;\n    on[i] = x;\n\
    \    int ids[4] = {p.c ? 2 * (i - 1) : -1, p.r ? 2 * (i - w) + 1 : -1, p.c + 1\
    \ < w ? 2 * i : -1,\n                  p.r + 1 < h ? 2 * i + 1 : -1};\n    for\
    \ (int e : ids) {\n      if (e >= 0) {\n        auto [u, v] = edge(e);\n     \
    \   if (on[u] && on[v]) {\n          start[e] = t;\n        } else if (start[e]\
    \ >= 0) {\n          close(e, t);\n        }\n      }\n    }\n  }\n  for (int\
    \ e = 0; e < 2 * n; ++e) {\n    if (start[e] >= 0) {\n      close(e, Q + 1);\n\
    \    }\n  }\n  std::vector<std::array<int, 3>> undo;\n  auto root = [&](int i)\
    \ {\n    while (par[i] >= 0) {\n      i = par[i];\n    }\n    return i;\n  };\n\
    \  auto dfs = [&](auto &&self, int q) -> void {\n    auto sz = undo.size();\n\
    \    for (auto [i, j] : seg[q]) {\n      int u = root(i), v = root(j);\n     \
    \ if (u == v) {\n        continue;\n      }\n      if (par[u] > par[v]) {\n  \
    \      std::swap(u, v);\n      }\n      undo.push_back({u, v, par[v]});\n    \
    \  par[u] += par[v];\n      par[v] = u;\n    }\n    if (q < K) {\n      self(self,\
    \ 2 * q);\n      self(self, 2 * q + 1);\n    } else if (q - K <= Q) {\n      ans[q\
    \ - K] = land[q - K] - int(undo.size());\n    }\n    while (undo.size() > sz)\
    \ {\n      auto [u, v, old] = undo.back();\n      undo.pop_back();\n      par[u]\
    \ -= old;\n      par[v] = old;\n    }\n  };\n  dfs(dfs, 1);\n  return ans;\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MutableLandComponentCounts.hpp
  requiredBy:
  - tests/sequence_grid2_31_samples.cpp
  - tests/sequence_grid2_31.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MutableLandComponentCounts.hpp
layout: document
title: "\u30BB\u30EB\u8A2D\u5B9A\u306E\u6642\u7CFB\u5217\u306B\u5BFE\u3059\u308B\u9678\
  \u5730\u9023\u7D50\u6210\u5206\u6570"
---

初期二値盤とセルを0または1に設定する更新列に対し、初期および各更新後に存在する1の四近傍連結成分数を求める。

## API

`mutable_land_component_counts(initial,writes)`。同値の再代入も時刻を一つ進める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MutableLandComponentCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=mutable_land_component_counts({"101"},{{{0,1},true},{{0,1},false}}); assert((p==std::vector<int>{2,1,2}));
}
~~~
{% endraw %}

## 正当性

各隣接辺が両端とも1である期間を半開区間として列挙し、時間軸の区間木へ登録する。深さ優先走査中はロールバックDSUでその時刻の辺のみを合併。陸地数から成功した合併回数を引くと成分数になる。

## 計算量・制約

$V=HW$ とし時間 $O((V+Q)\log(Q+2)\log(V+2))$、空間 $O((V+Q)\log(Q+2))$。
