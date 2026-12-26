---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_07.cpp
    title: tests/sequence_grid2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeGridCycle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeGridCycle.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MonochromeGridCycle.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeGridCycle.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeGridCycle.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<Cell>> monochrome_grid_cycle(const Bits\
    \ &g) {\n  auto [h, w] = detail::shape(g);\n  int n = h * w;\n  std::vector<int>\
    \ parent(n, -1), depth(n);\n  for (int source = 0; source < n; ++source) {\n \
    \   if (parent[source] < 0) {\n      std::queue<int> q;\n      parent[source]\
    \ = source;\n      q.push(source);\n      while (!q.empty()) {\n        int v\
    \ = q.front();\n        q.pop();\n        for (int d = 0; d < 4; ++d) {\n    \
    \      int r = v / w + detail::dr[d], c = v % w + detail::dc[d];\n          if\
    \ (r < 0 || r >= h || c < 0 || c >= w || g[r][c] != g[v / w][v % w]) {\n     \
    \       continue;\n          }\n          int u = r * w + c;\n          if (parent[u]\
    \ < 0) {\n            parent[u] = v;\n            depth[u] = depth[v] + 1;\n \
    \           q.push(u);\n            continue;\n          }\n          if (parent[v]\
    \ == u || parent[u] == v) {\n            continue;\n          }\n          std::vector<Cell>\
    \ a, b;\n          auto append = [&](auto &path, int x) { path.push_back({x /\
    \ w, x % w}); };\n          int x = v, y = u;\n          while (x != y) {\n  \
    \          if (depth[x] >= depth[y]) {\n              append(a, x);\n        \
    \      x = parent[x];\n            } else {\n              append(b, y);\n   \
    \           y = parent[y];\n            }\n          }\n          append(a, x);\n\
    \          a.insert(a.end(), b.rbegin(), b.rend());\n          append(a, v);\n\
    \          return a;\n        }\n      }\n    }\n  }\n  return std::nullopt;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonochromeGridCycle.hpp
  requiredBy:
  - tests/sequence_grid2_07.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonochromeGridCycle.hpp
layout: document
title: "\u540C\u3058\u8272\u306E\u5347\u76EE\u3060\u3051\u3092\u9806\u306B\u6B69\u3044\
  \u3066\u4E00\u5468\u3067\u304D\u308B\u304B"
---

文字色の長方形盤で、四近傍の同色セルだけを使い、4個以上の異なるセルで単純閉路を作れるか求める。可能なら一周の順序を返す。

## API

`monochrome_grid_cycle(g)`。任意の1バイト文字が色。空盤には閉路なし。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromeGridCycle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=monochrome_grid_cycle({"aa","aa"});
    assert(a&&a->size()==5);
}
~~~
{% endraw %}

## 正当性

各同色成分の探索木を構築する。木辺でない同色辺があれば両端から親をたどって合流点を探す。木の一意な単純路とその辺は閉路を形成し、格子は二部かつ多重辺なしなので長さは4以上である。

## 計算量・制約

時間・領域 $O(HW)$。幅0では行検査 $O(H)$。
