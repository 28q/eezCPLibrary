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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointLetterPermutationCompletions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointLetterPermutationCompletions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DisjointLetterPermutationCompletions.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointLetterPermutationCompletions.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointLetterPermutationCompletions.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline int disjoint_letter_permutation_completions(const\
    \ Bits &g) {\n  constexpr int mod = 1000000007;\n  auto [n, w] = detail::shape(g);\n\
    \  if (n != w || n > 2000) {\n    throw std::invalid_argument(\"square size\"\
    );\n  }\n  std::array<std::vector<int>, 2> row, col;\n  for (int t = 0; t < 2;\
    \ ++t) {\n    row[t].assign(n, -1);\n    col[t].assign(n, -1);\n  }\n  bool invalid\
    \ = false;\n  for (int r = 0; r < n; ++r) {\n    for (int c = 0; c < n; ++c) {\n\
    \      if (g[r][c] == '.') {\n        continue;\n      }\n      int t = g[r][c]\
    \ - 'A';\n      if (t < 0 || t > 1) {\n        throw std::invalid_argument(\"\
    symbol\");\n      }\n      invalid |= row[t][r] != -1 || col[t][c] != -1;\n  \
    \    row[t][r] = c;\n      col[t][c] = r;\n    }\n  }\n  if (invalid) {\n    return\
    \ 0;\n  }\n  int bothr = 0, bothc = 0;\n  std::array<int, 2> left{}, ban{};\n\
    \  for (int i = 0; i < n; ++i) {\n    bothr += row[0][i] < 0 && row[1][i] < 0;\n\
    \    bothc += col[0][i] < 0 && col[1][i] < 0;\n    for (int t = 0; t < 2; ++t)\
    \ {\n      int opposite = row[1 - t][i];\n      left[t] += row[t][i] < 0;\n  \
    \    if (opposite >= 0 && row[t][i] < 0 && col[t][opposite] < 0) {\n        ++ban[t];\n\
    \      }\n    }\n  }\n  std::vector<std::int64_t> f(n + 1, 1), inv(n + 1, 1);\n\
    \  for (int i = 1; i <= n; ++i) {\n    f[i] = f[i - 1] * i % mod;\n  }\n  std::int64_t\
    \ p = f[n];\n  for (int e = mod - 2; e; e >>= 1) {\n    if (e & 1) {\n      inv[n]\
    \ = inv[n] * p % mod;\n    }\n    p = p * p % mod;\n  }\n  for (int i = n; i >\
    \ 0; --i) {\n    inv[i - 1] = inv[i] * i % mod;\n  }\n  auto C = [&](int a, int\
    \ b) { return f[a] * inv[b] % mod * inv[a - b] % mod; };\n  auto avoid = [&](int\
    \ total, int banned) {\n    std::int64_t v = 0;\n    for (int j = 0; j <= banned;\
    \ ++j) {\n      auto p = C(banned, j) * f[total - j] % mod;\n      v += j % 2\
    \ ? -p : p;\n    }\n    return (v % mod + mod) % mod;\n  };\n  std::int64_t out\
    \ = 0;\n  for (int k = 0; k <= std::min(bothr, bothc); ++k) {\n    auto ways =\
    \ C(bothr, k) * C(bothc, k) % mod * f[k] % mod;\n    for (int t = 0; t < 2; ++t)\
    \ {\n      ways = ways * avoid(left[t] - k, ban[t]) % mod;\n    }\n    out +=\
    \ k % 2 ? -ways : ways;\n  }\n  return static_cast<int>((out % mod + mod) % mod);\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisjointLetterPermutationCompletions.hpp
  requiredBy:
  - tests/sequence_grid2_16.cpp
  - tests/sequence_grid2_16_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointLetterPermutationCompletions.hpp
layout: document
title: "\u5404\u884C\u5404\u5217\u306BA\u3068B\u30921\u500B\u305A\u3064\u7F6E\u304F\
  \u90E8\u5206\u76E4\u306E\u88DC\u5B8C\u6570"
---

正方形盤に A,B の一部が固定されている。各セルには高々一文字とし、全ての行と列に A,B がそれぞれ1個ずつある最終盤の個数を法10^9+7で求める。

## API

`disjoint_letter_permutation_completions(g)`。文字は .,A,B。N≤2000。点数や最適配置ではなく補完数を求める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointLetterPermutationCompletions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(disjoint_letter_permutation_completions({"..",".."})==2);
}
~~~
{% endraw %}

## 正当性

A,B 各々では未使用行・列の全単射を埋める。新しいAとBが同じセルを使う事象を包除する。衝突 k 個は、両文字とも未使用の行・列から k 個ずつ選び対にするので、選び方は二項係数2個と k! の積。その行・列には固定文字はないため、残りのA補完における固定Bセルの禁止位置数は k に依存しない。禁止位置は異なる行・列に1つずつなので、その禁止も二項包除で数えられる。B側も同様。

## 計算量・制約

時間 $O(N^2)$、領域 $O(N)$（入力を除く）。
