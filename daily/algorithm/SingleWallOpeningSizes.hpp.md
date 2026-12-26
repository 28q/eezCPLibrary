---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_15.cpp
    title: tests/sequence_grid2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_15_samples.cpp
    title: tests/sequence_grid2_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleWallOpeningSizes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleWallOpeningSizes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SingleWallOpeningSizes.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleWallOpeningSizes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleWallOpeningSizes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline Matrix single_wall_opening_sizes(const Bits\
    \ &g) {\n  auto [h, w] = detail::bits(g);\n  int n = h * w;\n  std::vector<int>\
    \ id(n, -1), sizes;\n  auto each = [&](int v, auto cb) {\n    for (int d = 0;\
    \ d < 4; ++d) {\n      int r = v / w + detail::dr[d], c = v % w + detail::dc[d];\n\
    \      if (r >= 0 && r < h && c >= 0 && c < w) {\n        cb(r * w + c);\n   \
    \   }\n    }\n  };\n  for (int s = 0; s < n; ++s) {\n    if (id[s] >= 0 || g[s\
    \ / w][s % w] == '1') {\n      continue;\n    }\n    int i = static_cast<int>(sizes.size());\n\
    \    std::vector<int> q{s};\n    id[s] = i;\n    for (std::size_t t = 0; t < q.size();\
    \ ++t) {\n      each(q[t], [&](int u) {\n        if (id[u] < 0 && g[u / w][u %\
    \ w] == '0') {\n          id[u] = i;\n          q.push_back(u);\n        }\n \
    \     });\n    }\n    sizes.push_back(static_cast<int>(q.size()));\n  }\n  Matrix\
    \ ans(h, std::vector<std::int32_t>(w));\n  for (int v = 0; v < n; ++v) {\n   \
    \ if (id[v] >= 0) {\n      continue;\n    }\n    std::array<int, 4> neighbor{};\n\
    \    int count = 0, sum = 1;\n    each(v, [&](int u) {\n      int x = id[u];\n\
    \      if (x >= 0 &&\n          std::find(neighbor.begin(), neighbor.begin() +\
    \ count, x) == neighbor.begin() + count) {\n        neighbor[count++] = x;\n \
    \       sum += sizes[x];\n      }\n    });\n    ans[v / w][v % w] = sum;\n  }\n\
    \  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleWallOpeningSizes.hpp
  requiredBy:
  - tests/sequence_grid2_15.cpp
  - tests/sequence_grid2_15_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleWallOpeningSizes.hpp
layout: document
title: "\u5404\u58C1\u3092\u72EC\u7ACB\u306B1\u500B\u3060\u3051\u958B\u3044\u305F\u3068\
  \u304D\u305D\u306E\u4F4D\u7F6E\u304B\u3089\u5C4A\u304F\u5E83\u3055\u3092\u6C42\u3081\
  \u308B"
---

二値盤の各壁について、その壁だけを空きセルに変えた盤を考える。元の壁位置を含めて4近傍で到達可能なセル数をすべての壁について求める。

## API

`single_wall_opening_sizes(g)`。1=壁、0=空き。返す個数は剰余をとらない。各壁の変更は他の位置の答えに残らない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleWallOpeningSizes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto m=single_wall_opening_sizes({"000","010","000"});
    assert(m[1][1]==9 && m[0][0]==0);
}
~~~
{% endraw %}

## 正当性

元の空き成分にIDと面積を与える。壁を開けると、その周囲に接する空き成分の合併と壁セル自身だけが新しい成分になる。同じ成分が複数方向で接する場合にはIDを一度だけ加算する。

## 計算量・制約

時間・領域 $O(HW)$。
