---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_21.cpp
    title: tests/sequence_grid2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_21_samples.cpp
    title: tests/sequence_grid2_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AllDirectionLabelPaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllDirectionLabelPaths.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AllDirectionLabelPaths.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AllDirectionLabelPaths.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllDirectionLabelPaths.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint32_t all_direction_label_paths(const Bits &a) {\n  auto [h,\
    \ w] = detail::shape(a);\n  if (!h || !w) {\n    return 0;\n  }\n  using L = std::uint64_t;\n\
    \  constexpr L P = 998244353, F = 665496236;\n  std::vector<L> up(w);\n  up[0]\
    \ = 1;\n  L placements = 1, answer = 0;\n  for (int r = 0; r < h; ++r) {\n   \
    \ L left = 0;\n    for (int c = 0; c < w; ++c) {\n      char x = a[r][c];\n  \
    \    if (x != 'R' && x != 'D' && x != 'X' && x != '?') {\n        throw std::invalid_argument(\"\
    direction\");\n      }\n      L v = (up[c] + left) % P;\n      if (r == h - 1\
    \ && c == w - 1) {\n        answer = v;\n      }\n      if (x == '?') {\n    \
    \    placements = placements * 3 % P;\n        v = v * F % P;\n      }\n     \
    \ left = x == 'D' ? 0 : v;\n      up[c] = x == 'R' ? 0 : v;\n    }\n  }\n  return\
    \ answer * placements % P;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AllDirectionLabelPaths.hpp
  requiredBy:
  - tests/sequence_grid2_21.cpp
  - tests/sequence_grid2_21_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AllDirectionLabelPaths.hpp
layout: document
title: "\u53F3\u30FB\u4E0B\u30FB\u4E21\u65B9\u5411\u306E\u672A\u5B9A\u7FA9\u30BB\u30EB\
  \u306E\u88DC\u5B8C\u3068\u5358\u8ABF\u8DEF\u306E\u7D44\u6570"
---

右・下・両方を許す標識と未指定マスのある盤を与える。各未指定を三種いずれかに決め、許可された方向で左上から右下へ進む経路との組を何通り作れるか求める。

## API

`all_direction_label_paths(board)`。R は右、D は下、X は両方、? は未指定。終点の標識も補完する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AllDirectionLabelPaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(all_direction_label_paths({"??"})==6);
}
~~~
{% endraw %}

## 正当性

各未指定標識を三種から一様に選ぶと、ある一方向を通せる確率は2/3。単調路は同じマスを二度訪れず、現在地の標識は到達確率と独立。期待経路数をDPで足し、最後に全補完数を掛ける。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
