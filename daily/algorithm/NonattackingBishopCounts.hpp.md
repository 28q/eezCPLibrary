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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonattackingBishopCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonattackingBishopCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NonattackingBishopCounts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NonattackingBishopCounts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonattackingBishopCounts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::uint32_t nonattacking_bishop_counts(int\
    \ n, int k, std::uint32_t mod) {\n  if (n < 0 || n > 1000 || k < 0 || !mod) {\n\
    \    throw std::invalid_argument(\"size/count/mod\");\n  }\n  if (!k) {\n    return\
    \ 1 % mod;\n  }\n  if (n == 0 || k > (n == 1 ? 1 : 2 * n - 2)) {\n    return 0;\n\
    \  }\n  std::array<std::vector<int>, 2> lens;\n  for (int d = 1 - n; d < n; ++d)\
    \ {\n    lens[static_cast<unsigned>(d) & 1u].push_back(n - std::abs(d));\n  }\n\
    \  std::array<std::vector<std::uint32_t>, 2> dp;\n  for (int c = 0; c < 2; ++c)\
    \ {\n    std::sort(lens[c].begin(), lens[c].end());\n    dp[c].assign(k + 1, 0);\n\
    \    dp[c][0] = 1 % mod;\n    for (int len : lens[c]) {\n      for (int j = std::min(k,\
    \ len); j >= 1; --j) {\n        dp[c][j] = static_cast<std::uint32_t>(\n     \
    \       (dp[c][j] + std::uint64_t(dp[c][j - 1]) * (len - j + 1)) % mod);\n   \
    \   }\n    }\n  }\n  std::uint64_t ans = 0;\n  for (int j = 0; j <= k; ++j) {\n\
    \    ans = (ans + std::uint64_t(dp[0][j]) * dp[1][k - j]) % mod;\n  }\n  return\
    \ static_cast<std::uint32_t>(ans);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NonattackingBishopCounts.hpp
  requiredBy:
  - tests/sequence_grid2_16_samples.cpp
  - tests/sequence_grid2_16.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonattackingBishopCounts.hpp
layout: document
title: "\u969C\u5BB3\u306E\u306A\u3044\u6B63\u65B9\u5F62\u306B\u4E92\u3044\u306B\u53D6\
  \u308C\u306A\u3044\u30D3\u30B7\u30E7\u30C3\u30D7\u3092K\u500B\u7F6E\u304F\u6570"
---

空の N×N 盤から K 個のセルを選び、異なるどの2セルも同じ斜めの線上にない配置を数える。駒は区別しない。

## API

`nonattacking_bishop_counts(n,k,mod)`。N は0..1000。障害で射線を区切る最大配置問題ではなく、空盤で個数を指定して数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NonattackingBishopCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(nonattacking_bishop_counts(2,2,100)==4);
}
~~~
{% endraw %}

## 正当性

同じ色の一方向の対角線を短い順に並べる。それぞれに交差する反対方向の対角線集合は長さ順に包含され、先に j−1 個置いていれば現在の線で使える交点は長さ−(j−1)。置く・置かないを数え、最後に独立な黒と白の個数分布を合成する。

## 計算量・制約

時間 $O(N\log N+N\min(K,N))$、領域 $O(N+\min(K,N))$。
