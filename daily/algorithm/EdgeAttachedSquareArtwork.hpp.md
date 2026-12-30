---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_45.cpp
    title: tests/sequence_grid2_45.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_45_samples.cpp
    title: tests/sequence_grid2_45_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EdgeAttachedSquareArtwork.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EdgeAttachedSquareArtwork.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EdgeAttachedSquareArtwork.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EdgeAttachedSquareArtwork.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EdgeAttachedSquareArtwork.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\n\n\
    namespace eez::daily::board {\nstruct AttachedSquareArtwork {\n  std::vector<Cell>\
    \ tiles;\n  int height, width;\n};\ninline std::optional<AttachedSquareArtwork>\n\
    edge_attached_square_artwork(const std::vector<std::pair<int, int>> &ops) {\n\
    \  if (ops.size() >= std::size_t(std::numeric_limits<int>::max() - 1)) {\n   \
    \ throw std::length_error(\"tiles\");\n  }\n  AttachedSquareArtwork z{{Cell{0,\
    \ 0}}, 1, 1};\n  std::set<std::pair<int, int>> used{{0, 0}};\n  int a = 0, b =\
    \ 0, c = 0, d = 0;\n  for (auto [i, t] : ops) {\n    if (i < 0 || i >= int(z.tiles.size())\
    \ || t < 0 || t > 3) {\n      throw std::invalid_argument(\"attachment\");\n \
    \   }\n    auto p = z.tiles[i];\n    p.r += (t == 1) - (t == 3);\n    p.c += (t\
    \ == 2) - (t == 0);\n    if (!used.emplace(p.r, p.c).second) {\n      return {};\n\
    \    }\n    z.tiles.push_back(p);\n    a = std::min(a, p.r);\n    b = std::max(b,\
    \ p.r);\n    c = std::min(c, p.c);\n    d = std::max(d, p.c);\n  }\n  z.height\
    \ = b - a + 1;\n  z.width = d - c + 1;\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EdgeAttachedSquareArtwork.hpp
  requiredBy:
  - tests/sequence_grid2_45.cpp
  - tests/sequence_grid2_45_samples.cpp
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EdgeAttachedSquareArtwork.hpp
layout: document
title: "\u683C\u5B50\u6B63\u65B9\u5F62\u306E\u8FBA\u63A5\u7D9A\u306B\u3088\u308B\u5EA7\
  \u6A19\u914D\u7F6E\u3068\u5916\u63A5\u77E9\u5F62\u30FB\u91CD\u8907\u5224\u5B9A"
---

最初の単位タイルを原点に置く。各追加タイルを、以前に置いた任意の一枚の指定辺に接着する。全座標・外枠を求め、同じ位置を使う指示を検出する。

## API

`edge_attached_square_artwork(ops)`。各対は0始まりの親番号と方向0=左,1=下,2=右,3=上。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EdgeAttachedSquareArtwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=edge_attached_square_artwork({{0,0},{0,3}});assert(z&&z->width==2&&z->height==2);
}
~~~
{% endraw %}

## 正当性

既設の親の座標に単位ベクトルを足して次座標を特定する。占有集合で重複を除外し、縦横の極値差に一辺を足したものが外枠。

## 計算量・制約

時間 $O(N\log N)$、空間 $O(N)$。
