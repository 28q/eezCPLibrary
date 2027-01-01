---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_39.cpp
    title: tests/sequence_grid2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_39_samples.cpp
    title: tests/sequence_grid2_39_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryRetilingCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryRetilingCost.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BinaryRetilingCost.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryRetilingCost.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryRetilingCost.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t binary_retiling_cost(const Bits &a, const Bits &b, int\
    \ flip, int sw) {\n  auto [h, w] = detail::bits(a);\n  if (detail::bits(b) !=\
    \ detail::Shape{h, w} || flip < 0 || sw < 0) {\n    throw std::invalid_argument(\"\
    board or cost\");\n  }\n  using I = std::int64_t;\n  std::vector<Cell> p, q;\n\
    \  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      if\
    \ (a[i][j] != b[i][j]) {\n        (a[i][j] == '1' ? p : q).push_back({i, j});\n\
    \      }\n    }\n  }\n  int n = std::max(p.size(), q.size());\n  auto cost = [&](int\
    \ i, int j) -> I {\n    if (i >= int(p.size()) || j >= int(q.size())) {\n    \
    \  return flip;\n    }\n    I d = std::abs(p[i].r - q[j].r) + std::int64_t(std::abs(p[i].c\
    \ - q[j].c));\n    return std::min(I(2) * flip, d * sw);\n  };\n  std::vector<I>\
    \ u(n + 1), v(n + 1);\n  std::vector<int> match(n + 1), parent(n + 1);\n  for\
    \ (int i = 1; i <= n; ++i) {\n    match[0] = i;\n    int j = 0;\n    std::vector<I>\
    \ gap(n + 1, std::numeric_limits<I>::max());\n    std::vector<bool> used(n + 1);\n\
    \    do {\n      used[j] = true;\n      int k = match[j];\n      I d = std::numeric_limits<I>::max();\n\
    \      int best = 0;\n      for (int z = 1; z <= n; ++z) {\n        if (!used[z])\
    \ {\n          I red = cost(k - 1, z - 1) - u[k] - v[z];\n          if (red <\
    \ gap[z]) {\n            gap[z] = red;\n            parent[z] = j;\n         \
    \ }\n          if (gap[z] < d) {\n            d = gap[z];\n            best =\
    \ z;\n          }\n        }\n      }\n      for (int z = 0; z <= n; ++z) {\n\
    \        if (used[z]) {\n          u[match[z]] += d;\n          v[z] -= d;\n \
    \       } else {\n          gap[z] -= d;\n        }\n      }\n      j = best;\n\
    \    } while (match[j]);\n    do {\n      int t = parent[j];\n      match[j] =\
    \ match[t];\n      j = t;\n    } while (j);\n  }\n  return -v[0];\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BinaryRetilingCost.hpp
  requiredBy:
  - tests/sequence_grid2_39_samples.cpp
  - tests/sequence_grid2_39.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BinaryRetilingCost.hpp
layout: document
title: "\u4E8C\u8272\u76E4\u306E\u96A3\u63A5\u4EA4\u63DB\u3068\u4E00\u30DE\u30B9\u53CD\
  \u8EE2\u3092\u4F75\u7528\u3059\u308B\u6700\u5C0F\u8CBB\u7528\u3092\u6C42\u3081\u308B"
---

二色の出発盤と目標盤が与えられる。一マスの色を反転する費用F、上下左右に隣接する二セルを交換する費用Sのもとで、目標と一致させる最小費用を求める。

## API

`binary_retiling_cost(from,to,flip,swap)`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BinaryRetilingCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits a,b; a.emplace_back("100"); b.emplace_back("001");
    assert(binary_retiling_cost(a,b,10,2)==4);
}
~~~
{% endraw %}

## 正当性

余剰1と不足1を対応させると、マンハッタン距離dの移動には dS、両端で反転すれば2Fかかる。任意の操作列の1の流れを分解するとこの割当により下から評価できる。逆に割当の流れから循環を消し、起点余剰・終点不足の経路で途中の1を終点側から空きへ順送りすれば流量一単位を距離ぶんの交換で運べる。対応のないセルは反転で処理する。ハンガリー法で最小割当を選ぶ。

## 計算量・制約

$K=\max(\#\mathrm{余剰},\#\mathrm{不足})$。時間 $O(HW+K^3)$、空間 $O(K)$、不一致の少ない盤面向け。両費用は非負の32bit整数。
