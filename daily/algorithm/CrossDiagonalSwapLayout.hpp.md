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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CrossDiagonalSwapLayout.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossDiagonalSwapLayout.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CrossDiagonalSwapLayout.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CrossDiagonalSwapLayout.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossDiagonalSwapLayout.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct CrossDiagonalOrder {\n  std::vector<int> rows, cols;\n};\ninline std::optional<CrossDiagonalOrder>\
    \ cross_diagonal_swap_layout(const Bits &g) {\n  auto [n, w] = detail::bits(g);\n\
    \  if (n != w || !(n % 2)) {\n    throw std::invalid_argument(\"odd square\");\n\
    \  }\n  std::vector<std::vector<int>> a(n), b(n);\n  for (int r = 0; r < n; ++r)\
    \ {\n    for (int c = 0; c < n; ++c) {\n      if (g[r][c] == '1') {\n        if\
    \ (a[r].size() == 2 || b[c].size() == 2) {\n          return {};\n        }\n\
    \        a[r].push_back(c);\n        b[c].push_back(r);\n      }\n    }\n  }\n\
    \  CrossDiagonalOrder z{std::vector<int>(n, -1), std::vector<int>(n, -1)};\n \
    \ int at = 0;\n  std::vector<bool> seen(n);\n  for (int r = 0; r < n; ++r) {\n\
    \    if (seen[r]) {\n      continue;\n    }\n    if (a[r].size() == 1) {\n   \
    \   int c = a[r][0];\n      if (b[c].size() != 1 || z.rows[n / 2] != -1) {\n \
    \       return {};\n      }\n      z.rows[n / 2] = r;\n      z.cols[n / 2] = c;\n\
    \    } else if (a[r].size() == 2) {\n      int u = a[r][0], v = a[r][1];\n   \
    \   if (b[u] != b[v] || b[u].size() != 2 || at >= n / 2) {\n        return {};\n\
    \      }\n      int s = b[u][0] ^ b[u][1] ^ r;\n      seen[s] = true;\n      z.rows[at]\
    \ = r;\n      z.rows[n - 1 - at] = s;\n      z.cols[at] = u;\n      z.cols[n -\
    \ 1 - at] = v;\n      ++at;\n    } else {\n      return {};\n    }\n  }\n  if\
    \ (z.rows[n / 2] < 0 || at != n / 2) {\n    return {};\n  }\n  return z;\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CrossDiagonalSwapLayout.hpp
  requiredBy:
  - tests/sequence_grid2_39_samples.cpp
  - tests/sequence_grid2_39.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CrossDiagonalSwapLayout.hpp
layout: document
title: "\u884C\u30FB\u5217\u306E\u4E26\u3079\u66FF\u3048\u3067\u4E8C\u672C\u306E\u5BFE\
  \u89D2\u7DDA\u3060\u3051\u306B\u5370\u3092\u96C6\u3081\u308B"
---

奇数次の二値正方形行列の行と列を自由に交換できる。主対角線と反対対角線上のセルだけが1となる配置にできるか判定し、可能なら行と列の順序を返す。

## API

`cross_diagonal_swap_layout(bits)`。奇数次のみ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CrossDiagonalSwapLayout.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("001"); b.emplace_back("110"); b.emplace_back("110");
    auto z=cross_diagonal_swap_layout(b); assert(z && z->rows[1]==0 && z->cols[1]==2);
}
~~~
{% endraw %}

## 正当性

X字盤の行・列の二部関係は中央の単独辺一つと、それ以外の互いに素な完全二部2対2からなる。逆に各2対2を上下・左右の対称位置に配置すればよい。

## 計算量・制約

時間 $O(N^2)$、追加空間 $O(N)$。
