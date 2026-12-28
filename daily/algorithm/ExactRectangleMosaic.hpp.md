---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_41.cpp
    title: tests/sequence_grid2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_41_samples.cpp
    title: tests/sequence_grid2_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactRectangleMosaic.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactRectangleMosaic.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExactRectangleMosaic.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactRectangleMosaic.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactRectangleMosaic.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct MosaicRect {\n  int x0, y0, x1, y1;\n};\n\
    struct RectangleMosaicAudit {\n  bool perfect;\n  MosaicRect region;\n  int multiplicity;\n\
    };\ninline RectangleMosaicAudit exact_rectangle_mosaic(const std::vector<MosaicRect>\
    \ &a) {\n  if (a.empty()) {\n    throw std::invalid_argument(\"empty\");\n  }\n\
    \  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 16)) {\n    throw\
    \ std::length_error(\"size\");\n  }\n  std::vector<std::array<int, 4>> e;\n  std::vector<int>\
    \ ys;\n  for (auto p : a) {\n    if (p.x0 >= p.x1 || p.y0 >= p.y1) {\n      throw\
    \ std::invalid_argument(\"invalid rectangle\");\n    }\n    e.push_back({p.x0,\
    \ p.y0, p.y1, 1});\n    e.push_back({p.x1, p.y0, p.y1, -1});\n    ys.push_back(p.y0);\n\
    \    ys.push_back(p.y1);\n  }\n  std::sort(e.begin(), e.end());\n  std::sort(ys.begin(),\
    \ ys.end());\n  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());\n  int\
    \ n = ys.size() - 1;\n  std::vector<int> lo(4 * n + 4), hi(lo), tag(lo);\n  auto\
    \ id = [&](int y) { return int(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin());\
    \ };\n  auto upd = [&](auto &&self, int k, int l, int r, int u, int v, int d)\
    \ -> void {\n    if (v <= l || r <= u) {\n      return;\n    }\n    if (u <= l\
    \ && r <= v) {\n      tag[k] += d;\n      lo[k] += d;\n      hi[k] += d;\n   \
    \   return;\n    }\n    int m = (l + r) / 2;\n    self(self, 2 * k, l, m, u, v,\
    \ d);\n    self(self, 2 * k + 1, m, r, u, v, d);\n    lo[k] = tag[k] + std::min(lo[k\
    \ * 2], lo[k * 2 + 1]);\n    hi[k] = tag[k] + std::max(hi[k * 2], hi[k * 2 + 1]);\n\
    \  };\n  for (std::size_t i = 0; i < e.size();) {\n    int x = e[i][0];\n    do\
    \ {\n      auto v = e[i++];\n      upd(upd, 1, 0, n, id(v[1]), id(v[2]), v[3]);\n\
    \    } while (i < e.size() && e[i][0] == x);\n    if (i == e.size()) {\n     \
    \ break;\n    }\n    if (lo[1] != 1 || hi[1] != 1) {\n      int k = 1, l = 0,\
    \ r = n, base = 0;\n      while (r - l > 1) {\n        int m = (l + r) / 2;\n\
    \        base += tag[k];\n        k *= 2;\n        if (base + lo[k] != 1 || base\
    \ + hi[k] != 1) {\n          r = m;\n        } else {\n          ++k;\n      \
    \    l = m;\n        }\n      }\n      return {false, {x, ys[l], e[i][0], ys[r]},\
    \ base + lo[k]};\n    }\n  }\n  return {true, {e.front()[0], ys.front(), e.back()[0],\
    \ ys.back()}, 1};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactRectangleMosaic.hpp
  requiredBy:
  - tests/sequence_grid2_41.cpp
  - tests/sequence_grid2_41_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactRectangleMosaic.hpp
layout: document
title: "\u4E0E\u3048\u305F\u9577\u65B9\u5F62\u30BF\u30A4\u30EB\u306B\u91CD\u306A\u308A\
  \u3082\u7A7A\u9699\u3082\u306A\u3044\u304B\u53B3\u5BC6\u306B\u5224\u5B9A\u3059\u308B"
---

軸に平行な正面積の整数長方形からなる集合を与える。全タイルがその外接長方形をちょうど一重に被覆するか調べ、違う場合は空隙または重複があるセル領域を返す。

## API

`exact_rectangle_mosaic(rects)`。各長方形は(x0,y0,x1,y1)の半開区間。空集合は盤なしとして拒否。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExactRectangleMosaic.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<MosaicRect>a{{0,0,1,2},{1,0,2,2}}; auto z=exact_rectangle_mosaic(a); assert(z.perfect);
}
~~~
{% endraw %}

## 正当性

x端点間の縦帯では被覆は一定。y端点で離散化した区間に掃引イベントを加減し、最小被覆と最大被覆がともに1なら帯全体が正しい。条件に反した葉に降りると反例領域が得られる。

## 計算量・制約

タイル数 $N$ に対して時間 $O(N\log N)$、空間 $O(N)$。座標積は計算しない。
