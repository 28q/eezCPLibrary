---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_16.cpp
    title: tests/sequence_grid2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_16_samples.cpp
    title: tests/sequence_grid2_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseTrapMonotonePaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseTrapMonotonePaths.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SparseTrapMonotonePaths.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseTrapMonotonePaths.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseTrapMonotonePaths.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int sparse_trap_monotone_paths(int h, int w, const std::vector<Cell>\
    \ &traps) {\n  constexpr int mod = 1000000007;\n  if (h < 1 || w < 1 || std::int64_t(h)\
    \ + w - 2 >= mod) {\n    throw std::invalid_argument(\"dimensions\");\n  }\n \
    \ std::vector<std::pair<int, int>> points;\n  bool blocked = false;\n  for (auto\
    \ p : traps) {\n    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {\n      throw\
    \ std::invalid_argument(\"trap\");\n    }\n    blocked |= (p.r == 0 && p.c ==\
    \ 0) || (p.r == h - 1 && p.c == w - 1);\n    points.emplace_back(p.r, p.c);\n\
    \  }\n  if (blocked) {\n    return 0;\n  }\n  std::sort(points.begin(), points.end());\n\
    \  points.erase(std::unique(points.begin(), points.end()), points.end());\n  points.emplace_back(h\
    \ - 1, w - 1);\n  int L = h + w - 2;\n  std::vector<int> f(L + 1, 1), inv(L +\
    \ 1, 1);\n  for (int i = 1; i <= L; ++i) {\n    f[i] = std::int64_t(f[i - 1])\
    \ * i % mod;\n  }\n  auto power = [&](std::int64_t a, int t) {\n    std::int64_t\
    \ x = 1;\n    while (t) {\n      if (t & 1) {\n        x = x * a % mod;\n    \
    \  }\n      a = a * a % mod;\n      t >>= 1;\n    }\n    return static_cast<int>(x);\n\
    \  };\n  inv[L] = power(f[L], mod - 2);\n  for (int i = L; i > 0; --i) {\n   \
    \ inv[i - 1] = std::int64_t(inv[i]) * i % mod;\n  }\n  auto ways = [&](int r,\
    \ int c) -> std::int64_t {\n    if (r < 0 || c < 0) {\n      return 0;\n    }\n\
    \    return std::int64_t(f[r + c]) * inv[r] % mod * inv[c] % mod;\n  };\n  std::vector<int>\
    \ dp(points.size());\n  for (std::size_t i = 0; i < points.size(); ++i) {\n  \
    \  auto [r, c] = points[i];\n    std::int64_t x = ways(r, c);\n    for (std::size_t\
    \ j = 0; j < i; ++j) {\n      auto [a, b] = points[j];\n      x = (x - std::int64_t(dp[j])\
    \ * ways(r - a, c - b)) % mod;\n    }\n    dp[i] = static_cast<int>((x + mod)\
    \ % mod);\n  }\n  return dp.back();\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SparseTrapMonotonePaths.hpp
  requiredBy:
  - tests/sequence_grid2_16.cpp
  - tests/sequence_grid2_16_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseTrapMonotonePaths.hpp
layout: document
title: "\u5927\u304D\u306A\u76E4\u3067\u5217\u6319\u3055\u308C\u305F\u5C11\u6570\u306E\
  \u7F60\u3092\u8E0F\u307E\u306A\u3044\u53F3\u4E0B\u7D4C\u8DEF\u6570"
---

縦横が大きく罠の座標だけが少数与えられる盤で、左上から右下へ右・下移動を行う。どの罠にも着地しない経路の個数を法10^9+7で求める。

## API

`sparse_trap_monotone_paths(h,w,traps)`。添字0始まり。重複罠を許し、開始・終了が罠なら0。H+W−2 は法未満。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseTrapMonotonePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(sparse_trap_monotone_paths(3,3,{{1,1}})==2);
}
~~~
{% endraw %}

## 正当性

行・列順に罠と終点を並べる。各点への全単調路から、先に踏んだ最初の罠を経由する経路数を引く。罠の座標の半順序に従い、手前の罠まで他に踏まない数とその後の制約なし二項係数を掛ければ各不適格経路が一度だけ除かれる。

## 計算量・制約

罠 $P$ 個として時間 $O(H+W+P^2+\log p)$、領域 $O(H+W+P)$（$p=10^9+7$）。
