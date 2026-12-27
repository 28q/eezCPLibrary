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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SplitterMirrorIllumination.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SplitterMirrorIllumination.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SplitterMirrorIllumination.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SplitterMirrorIllumination.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SplitterMirrorIllumination.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct MirrorIllumination {\n  Matrix directions;\n\
    \  int count;\n};\ninline MirrorIllumination splitter_mirror_illumination(const\
    \ std::vector<std::string> &a, Cell s,\n                                     \
    \                  int d) {\n  auto [h, w] = detail::shape(a);\n  if (s.r < 0\
    \ || s.c < 0 || s.r >= h || s.c >= w || d < 0 || d > 3) {\n    throw std::invalid_argument(\"\
    beam entry\");\n  }\n  for (auto &r : a) {\n    if (r.find_first_not_of(\"./\\\
    \\|-\") != std::string::npos) {\n      throw std::invalid_argument(\"optic\");\n\
    \    }\n  }\n  MirrorIllumination z{Matrix(h, std::vector<int>(w)), 0};\n  std::vector<std::array<int,\
    \ 3>> q{{s.r, s.c, d}};\n  while (!q.empty()) {\n    auto [r, c, k] = q.back();\n\
    \    q.pop_back();\n    int &seen = z.directions[r][c];\n    if (seen >> k & 1)\
    \ {\n      continue;\n    }\n    if (!seen) {\n      ++z.count;\n    }\n    seen\
    \ |= 1 << k;\n    auto send = [&](int dir) {\n      int y = r + detail::dr[dir],\
    \ x = c + detail::dc[dir];\n      if (y >= 0 && x >= 0 && y < h && x < w) {\n\
    \        q.push_back({y, x, dir});\n      }\n    };\n    char ch = a[r][c];\n\
    \    if (ch == '/') {\n      send(k ^ 1);\n    } else if (ch == '\\\\') {\n  \
    \    send(k ^ 3);\n    } else if (ch == '|' && k % 2) {\n      send(0);\n    \
    \  send(2);\n    } else if (ch == '-' && k % 2 == 0) {\n      send(1);\n     \
    \ send(3);\n    } else {\n      send(k);\n    }\n  }\n  return z;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SplitterMirrorIllumination.hpp
  requiredBy:
  - tests/sequence_grid2_37_samples.cpp
  - tests/sequence_grid2_37.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SplitterMirrorIllumination.hpp
layout: document
title: "\u53CD\u5C04\u93E1\u3068\u5206\u5C90\u5668\u306E\u76E4\u3067\u5149\u304C\u4E00\
  \u5EA6\u3067\u3082\u5C4A\u304F\u30BB\u30EB\u3092\u6C42\u3081\u308B"
---

空・斜め鏡・縦横の分岐器の盤で、指定セルへ入る光の進行方向から出発する。鏡は直角に反射し、分岐器は向きが合わない光だけを2本へ分ける。照らされる領域を求める。

## API

`splitter_mirror_illumination(board,start,d)`。方向は上・右・下・左が0〜3。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SplitterMirrorIllumination.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=splitter_mirror_illumination({".|.","..."},{0,0},1); assert(z.count==3);
}
~~~
{% endraw %}

## 正当性

位置と入射方向が同じなら以後の分岐は決まっている。到達した有向状態の集合を一回ずつ辿れば、光がループしたり分岐後に合流しても取りこぼしも二重計数もない。

## 計算量・制約

時間・空間ともに $O(HW)$。
