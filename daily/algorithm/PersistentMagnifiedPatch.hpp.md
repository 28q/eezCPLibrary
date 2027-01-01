---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_47.cpp
    title: tests/sequence_grid2_47.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_47_samples.cpp
    title: tests/sequence_grid2_47_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PersistentMagnifiedPatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PersistentMagnifiedPatch.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PersistentMagnifiedPatch.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PersistentMagnifiedPatch.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PersistentMagnifiedPatch.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include <set>\n\nnamespace eez::daily::board {\ninline std::vector<Cell> persistent_magnified_patch(const\
    \ Bits &a) {\n  auto [h, w] = detail::shape(a);\n  if (h > 20 || w > 20) {\n \
    \   throw std::length_error(\"20x20\");\n  }\n  if (!h || !w) {\n    return {};\n\
    \  }\n  for (auto &r : a) {\n    for (char v : r) {\n      if (v != 'B' && v !=\
    \ 'W') {\n        throw std::invalid_argument(\"B/W\");\n      }\n    }\n  }\n\
    \  std::set<std::array<char, 4>> pal;\n  for (int i = 0; i < std::max(h - 1, 1);\
    \ ++i) {\n    for (int j = 0; j < std::max(w - 1, 1); ++j) {\n      pal.insert({a[i][j],\
    \ a[i][std::min(w - 1, j + 1)], a[std::min(h - 1, i + 1)][j],\n              \
    \    a[std::min(h - 1, i + 1)][std::min(w - 1, j + 1)]});\n    }\n  }\n  std::vector<Cell>\
    \ best;\n  for (auto p : pal) {\n    for (int x = 0; x <= h; ++x) {\n      for\
    \ (int y = 0; y <= w; ++y) {\n        std::vector<bool> ok(h * w);\n        for\
    \ (int r = 0; r < h; ++r) {\n          for (int c = 0; c < w; ++c) {\n       \
    \     ok[r * w + c] = a[r][c] == p[2 * (r >= x) + (c >= y)];\n          }\n  \
    \      }\n        for (int s = 0; s < h * w; ++s) {\n          if (ok[s]) {\n\
    \            std::vector<Cell> q{{s / w, s % w}};\n            ok[s] = false;\n\
    \            for (std::size_t i = 0; i < q.size(); ++i) {\n              for (int\
    \ d = 0; d < 4; ++d) {\n                int r = q[i].r + detail::dr[d], c = q[i].c\
    \ + detail::dc[d];\n                if (r >= 0 && r < h && c >= 0 && c < w &&\
    \ ok[r * w + c]) {\n                  ok[r * w + c] = false;\n               \
    \   q.push_back({r, c});\n                }\n              }\n            }\n\
    \            if (q.size() > best.size()) {\n              best = std::move(q);\n\
    \            }\n          }\n        }\n      }\n    }\n  }\n  return best;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PersistentMagnifiedPatch.hpp
  requiredBy:
  - tests/sequence_grid2_47.cpp
  - tests/sequence_grid2_47_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PersistentMagnifiedPatch.hpp
layout: document
title: "\u53CD\u5FA9\u62E1\u5927\u3055\u308C\u305F\u683C\u5B50\u90E8\u5206\u884C\u5217\
  \u306B\u5E38\u306B\u73FE\u308C\u308B\u6700\u5927\u9023\u7D50\u30D1\u30BF\u30FC\u30F3"
---

各セルを同じ色の2×2で置換する拡大を繰り返す。元の二色盤から選ぶ四連結セル集合のうち、任意に大きな拡大段階にも平行移動で現れるものの最大サイズと一例を返す。

## API

`persistent_magnified_patch(board)`。B/W、最大20×20。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PersistentMagnifiedPatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("BW");assert(persistent_magnified_patch(b).size()==2);
}
~~~
{% endraw %}

## 正当性

十分に拡大すると元盤より大きい一色ブロックが並び、模様の外接矩形が跨ぐ境界は縦横それぞれ最大一本。元の隣接2×2色と境界位置の全組を試し、一致セルの最大連結成分を取る。縦・横しか跨がない場合も端の境界で含む。

## 計算量・制約

セル数 $V$ として時間 $O(16V(H+1)(W+1))$、空間 $O(V)$。
