---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_22.cpp
    title: tests/sequence_grid2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_22_samples.cpp
    title: tests/sequence_grid2_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PlusSilhouetteCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PlusSilhouetteCover.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PlusSilhouetteCover.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PlusSilhouetteCover.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PlusSilhouetteCover.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct PlusSilhouetteStamp {\n  Cell center;\n  int radius;\n};\ninline std::optional<std::vector<PlusSilhouetteStamp>>\
    \ plus_silhouette_cover(const Bits &a) {\n  auto [h, w] = detail::bits(a);\n \
    \ int n = h * w;\n  std::vector<int> reach(n), v(w);\n  for (int r = 0; r < h;\
    \ ++r) {\n    int hor = 0;\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c]\
    \ == '0') {\n        hor = v[c] = 0;\n      } else {\n        ++hor;\n       \
    \ ++v[c];\n      }\n      reach[r * w + c] = std::min(hor, v[c]);\n    }\n  }\n\
    \  std::fill(v.begin(), v.end(), 0);\n  std::vector<int> dx(n), dy(n);\n  std::vector<PlusSilhouetteStamp>\
    \ out;\n  for (int r = h - 1; r >= 0; --r) {\n    int hor = 0;\n    for (int c\
    \ = w - 1; c >= 0; --c) {\n      if (a[r][c] == '0') {\n        hor = v[c] = 0;\n\
    \      } else {\n        ++hor;\n        ++v[c];\n      }\n      int d = std::min({hor,\
    \ v[c], reach[r * w + c]}) - 1;\n      if (d > 0) {\n        out.push_back({{r,\
    \ c}, d});\n        ++dx[r * w + c - d];\n        if (c + d + 1 < w) {\n     \
    \     --dx[r * w + c + d + 1];\n        }\n        ++dy[(r - d) * w + c];\n  \
    \      if (r + d + 1 < h) {\n          --dy[(r + d + 1) * w + c];\n        }\n\
    \      }\n    }\n  }\n  for (int i = 0; i < n; ++i) {\n    if (i % w) {\n    \
    \  dx[i] += dx[i - 1];\n    }\n    if (i >= w) {\n      dy[i] += dy[i - w];\n\
    \    }\n    if ((dx[i] > 0 || dy[i] > 0) != (a[i / w][i % w] == '1')) {\n    \
    \  return std::nullopt;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PlusSilhouetteCover.hpp
  requiredBy:
  - tests/sequence_grid2_22.cpp
  - tests/sequence_grid2_22_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PlusSilhouetteCover.hpp
layout: document
title: "\u8155\u306E\u3042\u308B\u5341\u5B57\u306E\u548C\u96C6\u5408\u3068\u3057\u3066\
  \u5370\u306E\u96C6\u5408\u3092\u518D\u73FE\u3059\u308B"
---

二値盤に対して上下左右の腕が同じ正の長さの十字を何枚でも重ね、1のセル集合をちょうど再現できるかを求める。可能なら配置を返す。

## API

`plus_silhouette_cover(mark)`。全て0なら空の解。各十字は盤内に収まり、0を覆わない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PlusSilhouetteCover.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=plus_silhouette_cover({"010","111","010"}); assert(p && p->size()==1 && p->front().radius==1);
}
~~~
{% endraw %}

## 正当性

各中心から四方向への連続長の最小で最大十字を決める。解にある十字は同じ中心の最大十字に拡大しても0を覆わない。その全ての和集合が目標に一致することが必要十分。横・縦の線分を差分加算して線形時間で被覆を検査する。

## 計算量・制約

時間・空間 $O(HW)$、十字の個数は高々 $HW$。
