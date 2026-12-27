---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_10.cpp
    title: tests/sequence_grid2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_10_samples.cpp
    title: tests/sequence_grid2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonopoleMagnetComponents.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonopoleMagnetComponents.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MonopoleMagnetComponents.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MonopoleMagnetComponents.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonopoleMagnetComponents.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<int> monopole_magnet_components(const Bits &g) {\n \
    \ auto [h, w] = detail::bits(g);\n  if (!h || !w) {\n    throw std::invalid_argument(\"\
    empty board\");\n  }\n  bool er = false, ec = false;\n  for (int r = 0; r < h;\
    \ ++r) {\n    int runs = 0;\n    for (int c = 0; c < w; ++c) {\n      if (g[r][c]\
    \ == '1' && (!c || g[r][c - 1] == '0')) {\n        ++runs;\n      }\n    }\n \
    \   if (runs > 1) {\n      return std::nullopt;\n    }\n    er |= runs == 0;\n\
    \  }\n  for (int c = 0; c < w; ++c) {\n    int runs = 0;\n    for (int r = 0;\
    \ r < h; ++r) {\n      if (g[r][c] == '1' && (!r || g[r - 1][c] == '0')) {\n \
    \       ++runs;\n      }\n    }\n    if (runs > 1) {\n      return std::nullopt;\n\
    \    }\n    ec |= runs == 0;\n  }\n  if (er != ec) {\n    return std::nullopt;\n\
    \  }\n  std::vector<bool> seen(h * w);\n  int result = 0;\n  for (int s = 0; s\
    \ < h * w; ++s) {\n    if (g[s / w][s % w] == '0' || seen[s]) {\n      continue;\n\
    \    }\n    ++result;\n    std::vector<int> q{s};\n    seen[s] = true;\n    for\
    \ (std::size_t i = 0; i < q.size(); ++i) {\n      int v = q[i];\n      for (int\
    \ d = 0; d < 4; ++d) {\n        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];\n\
    \        if (r >= 0 && r < h && c >= 0 && c < w && g[r][c] == '1' && !seen[r *\
    \ w + c]) {\n          seen[r * w + c] = true;\n          q.push_back(r * w +\
    \ c);\n        }\n      }\n    }\n  }\n  return result;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonopoleMagnetComponents.hpp
  requiredBy:
  - tests/sequence_grid2_10.cpp
  - tests/sequence_grid2_10_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonopoleMagnetComponents.hpp
layout: document
title: "\u78C1\u77F3\u3092\u901A\u305B\u308B\u884C\u5217\u306E\u9ED2\u533A\u9593\u6761\
  \u4EF6\u3092\u5224\u5B9A\u3057\u3066\u5FC5\u8981\u500B\u6570\u3092\u6C42\u3081\u308B"
---

黒白盤に対し、各行各列の黒セルが空または連続区間を成し、さらに空行が存在することと空列が存在することが同値かを判定する。条件を満たすとき黒の4連結成分数を求める。

## API

`monopole_magnet_components(g)`。0=白・1=黒、縦横正。すべて白でも0個として適格。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonopoleMagnetComponents.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(monopole_magnet_components({"100","010","001"})==3);
    assert(!monopole_magnet_components({"101"}));
}
~~~
{% endraw %}

## 正当性

各行・列の黒区間の開始を数えることで区間条件が判定できる。空行だけがある、または空列だけがある場合は行列両方向の配置条件と矛盾する。適格盤では黒の各連結成分に1個必要で、それぞれを1個で覆える。

## 計算量・制約

時間・領域 $O(HW)$。
