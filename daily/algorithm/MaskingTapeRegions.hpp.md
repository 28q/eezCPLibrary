---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_24.cpp
    title: tests/sequence_grid2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_24_samples.cpp
    title: tests/sequence_grid2_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaskingTapeRegions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaskingTapeRegions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaskingTapeRegions.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MaskingTapeRegions.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaskingTapeRegions.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::vector<std::int64_t> masking_tape_regions(int\
    \ w, int h,\n                                                      const std::vector<std::array<int,\
    \ 4>> &rs) {\n  if (w < 0 || h < 0 || rs.size() > 2000000) {\n    throw std::invalid_argument(\"\
    dimensions or rectangle count\");\n  }\n  std::vector<int> xs{0, w}, ys{0, h};\n\
    \  for (auto [x, y, X, Y] : rs) {\n    if (x < 0 || y < 0 || X > w || Y > h ||\
    \ x >= X || y >= Y) {\n      throw std::invalid_argument(\"tape rectangle\");\n\
    \    }\n    xs.push_back(x);\n    xs.push_back(X);\n    ys.push_back(y);\n   \
    \ ys.push_back(Y);\n  }\n  for (auto *p : {&xs, &ys}) {\n    std::sort(p->begin(),\
    \ p->end());\n    p->erase(std::unique(p->begin(), p->end()), p->end());\n  }\n\
    \  int W = xs.size(), H = ys.size();\n  if (std::int64_t(W) * H > 8000000) {\n\
    \    throw std::length_error(\"compressed grid\");\n  }\n  std::vector<int> a(W\
    \ * H);\n  auto index = [](const auto &v, int x) {\n    return int(std::lower_bound(v.begin(),\
    \ v.end(), x) - v.begin());\n  };\n  for (auto [x, y, X, Y] : rs) {\n    int l\
    \ = index(xs, x), r = index(xs, X), u = index(ys, y), d = index(ys, Y);\n    ++a[u\
    \ * W + l];\n    --a[d * W + l];\n    --a[u * W + r];\n    ++a[d * W + r];\n \
    \ }\n  for (int r = 0; r < H; ++r) {\n    for (int c = 1; c < W; ++c) {\n    \
    \  a[r * W + c] += a[r * W + c - 1];\n    }\n  }\n  for (int r = 1; r < H; ++r)\
    \ {\n    for (int c = 0; c < W; ++c) {\n      a[r * W + c] += a[(r - 1) * W +\
    \ c];\n    }\n  }\n  std::vector<std::int64_t> areas;\n  std::vector<int> q;\n\
    \  for (int r = 0; r + 1 < H; ++r) {\n    for (int c = 0; c + 1 < W; ++c) {\n\
    \      if (!a[r * W + c]) {\n        a[r * W + c] = -1;\n        q.assign(1, r\
    \ * W + c);\n        std::int64_t area = 0;\n        for (std::size_t t = 0; t\
    \ < q.size(); ++t) {\n          int i = q[t], y = i / W, x = i % W;\n        \
    \  area += std::int64_t(ys[y + 1] - ys[y]) * (xs[x + 1] - xs[x]);\n          for\
    \ (int k = 0; k < 4; ++k) {\n            int yy = y + detail::dr[k], xx = x +\
    \ detail::dc[k];\n            if (yy >= 0 && yy + 1 < H && xx >= 0 && xx + 1 <\
    \ W && !a[yy * W + xx]) {\n              a[yy * W + xx] = -1;\n              q.push_back(yy\
    \ * W + xx);\n            }\n          }\n        }\n        areas.push_back(area);\n\
    \      }\n    }\n  }\n  std::sort(areas.begin(), areas.end());\n  return areas;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaskingTapeRegions.hpp
  requiredBy:
  - tests/sequence_grid2_24.cpp
  - tests/sequence_grid2_24_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaskingTapeRegions.hpp
layout: document
title: "\u9577\u65B9\u5F62\u96C6\u5408\u3067\u8986\u308F\u308C\u3066\u3044\u306A\u3044\
  \u683C\u5B50\u306E\u56DB\u9023\u7D50\u6210\u5206\u9762\u7A4D"
---

幅・高さが既知の盤に重なりを許す軸平行の長方形テープを載せる。覆われていない単位マスを辺で連結する成分の個数と面積を求める。

## API

`masking_tape_regions(w,h,rects)`。矩形は {x1,y1,x2,y2} の半開区間。板の内部に含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaskingTapeRegions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=masking_tape_regions(5,3,{{2,0,3,3}}); assert((a==std::vector<std::int64_t>{6,6}));
}
~~~
{% endraw %}

## 正当性

全ての矩形境界で座標圧縮すれば、各圧縮セル内の被覆有無は一定で、正の長さの辺を共有する隣接関係も保たれる。二次元差分で被覆数を作り、未被覆セルを探索し元の面積で加算する。

## 計算量・制約

矩形数 $N$、圧縮格子点数 $S$、成分数 $C$ として時間 $O(N\log N+S+C\log C)$、空間 $O(N+S)$。圧縮格子点は800万以下。
