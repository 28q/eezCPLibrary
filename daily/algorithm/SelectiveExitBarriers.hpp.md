---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_06.cpp
    title: tests/sequence_grid2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_06_samples.cpp
    title: tests/sequence_grid2_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SelectiveExitBarriers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelectiveExitBarriers.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SelectiveExitBarriers.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SelectiveExitBarriers.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelectiveExitBarriers.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<Bits> selective_exit_barriers(Bits g) {\n  auto [h,\
    \ w] = detail::shape(g);\n  if (!h || !w) {\n    throw std::invalid_argument(\"\
    empty\");\n  }\n  auto near = [&](int i, int j, auto f) {\n    for (int d = 0;\
    \ d < 4; ++d) {\n      int r = i + detail::dr[d], c = j + detail::dc[d];\n   \
    \   if (r >= 0 && r < h && c >= 0 && c < w) {\n        f(r, c);\n      }\n   \
    \ }\n  };\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n\
    \      char s = g[i][j];\n      if (s != '#' && s != '.' && s != 'B' && s != 'G')\
    \ {\n        throw std::invalid_argument(\"cell\");\n      }\n      if (s == 'B')\
    \ {\n        near(i, j, [&](int r, int c) {\n          if (g[r][c] == '.') {\n\
    \            g[r][c] = '#';\n          }\n        });\n      }\n    }\n  }\n \
    \ std::vector<bool> seen(h * w);\n  std::queue<Cell> q;\n  if (g.back().back()\
    \ != '#') {\n    q.push({h - 1, w - 1});\n    seen.back() = true;\n  }\n  while\
    \ (!q.empty()) {\n    auto [i, j] = q.front();\n    q.pop();\n    near(i, j, [&](int\
    \ r, int c) {\n      if (!seen[r * w + c] && g[r][c] != '#') {\n        seen[r\
    \ * w + c] = true;\n        q.push({r, c});\n      }\n    });\n  }\n  for (int\
    \ i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      if ((g[i][j]\
    \ == 'B' && seen[i * w + j]) || (g[i][j] == 'G' && !seen[i * w + j])) {\n    \
    \    return std::nullopt;\n      }\n    }\n  }\n  return g;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SelectiveExitBarriers.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  - tests/sequence_grid2_06_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SelectiveExitBarriers.hpp
layout: document
title: "\u4E00\u65B9\u306E\u9802\u70B9\u96C6\u5408\u3060\u3051\u3092\u51FA\u53E3\u3078\
  \u9023\u7D50\u3067\u304D\u308B\u969C\u5BB3\u30BB\u30EB\u914D\u7F6E"
---

壁、空き床、良い駒 G と悪い駒 B の配置がある。空き床の一部を壁にしてすべての G を右下の出口に通し、どの B も出口に届かなくする配置を求める。

## API

`selective_exit_barriers(g)`。空きは `.`、壁は `#`。GとBは歩行を妨げない。空きの出口そのものを塞いでもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SelectiveExitBarriers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(selective_exit_barriers({"G..","..B","..."}).has_value()==false);
}
~~~
{% endraw %}

## 正当性

解で使用するGから出口までの経路はどれもBの隣のセルを通れない。通った場合はBもそこから出口に到達する。したがってBの周囲の空き床を全閉鎖しても既存解のGの経路を損なわない。Bの隣のGや出口上のBは到達条件を同時に満たせないため、最後に出口の成分を直接検証する。

## 計算量・制約

時間・領域 $O(HW)$。
