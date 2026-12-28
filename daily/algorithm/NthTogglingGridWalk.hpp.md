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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NthTogglingGridWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NthTogglingGridWalk.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NthTogglingGridWalk.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NthTogglingGridWalk.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NthTogglingGridWalk.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ToggleWalk {\n  Cell exit;\n  std::vector<Cell> path;\n};\ninline\
    \ ToggleWalk nth_toggling_grid_walk(const Bits &a, std::uint64_t n) {\n  auto\
    \ [h, w] = detail::bits(a);\n  if (!h || !w || !n) {\n    throw std::invalid_argument(\"\
    nonempty, n>=1\");\n  }\n  std::vector<std::uint64_t> v(h * w);\n  v[0] = n -\
    \ 1;\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n   \
    \   auto z = v[r * w + c], right = z / 2 + ((z & 1) && a[r][c] == '1');\n    \
    \  if (c + 1 < w) {\n        v[r * w + c + 1] += right;\n      }\n      if (r\
    \ + 1 < h) {\n        v[(r + 1) * w + c] += z - right;\n      }\n    }\n  }\n\
    \  ToggleWalk z{};\n  Cell p{0, 0};\n  while (p.r < h && p.c < w) {\n    z.path.push_back(p);\n\
    \    if ((a[p.r][p.c] == '1') != bool(v[p.r * w + p.c] & 1)) {\n      ++p.c;\n\
    \    } else {\n      ++p.r;\n    }\n  }\n  z.exit = p;\n  return z;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NthTogglingGridWalk.hpp
  requiredBy:
  - tests/sequence_grid2_45.cpp
  - tests/sequence_grid2_45_samples.cpp
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NthTogglingGridWalk.hpp
layout: document
title: "\u901A\u904E\u3067\u77E2\u5370\u304C\u53CD\u8EE2\u3059\u308B\u6563\u6B69\u306E\
  \u7B2CN\u56DE\u306E\u51FA\u53E3\u3068\u7D4C\u8DEF\u3092\u6C42\u3081\u308B"
---

右または下を向く矢印の盤を与える。左上から矢印に従い、離れたセルは毎回反転する。N回目に初めて盤外へ出る座標を求める。

## API

`nth_toggling_grid_walk(bits,n)`。0は下、1は右、n≥1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NthTogglingGridWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("10");assert(nth_toggling_grid_walk(b,2).exit==(Cell{1,0}));
}
~~~
{% endraw %}

## 正当性

先行N−1人の流量を左上から配る。各マスで半数ずつが右下に流れ、奇数なら初期向きに一人多い。最後の人の方向はこの人数の偶奇で決まる。

## 計算量・制約

時間・空間 $O(HW)$。回数は符号なし64bit。
