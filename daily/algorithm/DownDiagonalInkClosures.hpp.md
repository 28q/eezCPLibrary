---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DownDiagonalInkClosures.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownDiagonalInkClosures.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DownDiagonalInkClosures.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DownDiagonalInkClosures.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownDiagonalInkClosures.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint32_t down_diagonal_ink_closures(const Bits &a, std::uint32_t\
    \ mod) {\n  auto [h, w] = detail::bits(a);\n  if (!mod) {\n    throw std::invalid_argument(\"\
    modulus\");\n  }\n  std::vector<std::uint32_t> dp(h + 1);\n  dp[h] = 1 % mod;\n\
    \  for (int c = 0; c < w; ++c) {\n    int top = h;\n    for (int r = 0; r < h;\
    \ ++r) {\n      if (a[r][c] == '1') {\n        top = r;\n        break;\n    \
    \  }\n    }\n    std::vector<std::uint32_t> suf(h + 2), next(h + 1);\n    for\
    \ (int r = h; r >= 0; --r) {\n      suf[r] = (std::uint64_t(suf[r + 1]) + dp[r])\
    \ % mod;\n    }\n    for (int r = 0; r <= top; ++r) {\n      next[r] = suf[std::max(0,\
    \ r - 1)];\n    }\n    dp.swap(next);\n  }\n  std::uint64_t ans = 0;\n  for (auto\
    \ x : dp) {\n    ans = (ans + x) % mod;\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DownDiagonalInkClosures.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DownDiagonalInkClosures.hpp
layout: document
title: "\u9078\u629E\u30BB\u30EB\u3092\u4E0B\u30FB\u53F3\u4E0B\u65B9\u5411\u306B\u9589\
  \u5305\u3059\u308B\u4E8C\u5024\u884C\u5217\u306E\u500B\u6570"
---

既に黒いマスを保って任意の床を塗り足す。全ての黒マスの直下・右下も（存在すれば）黒となる完成盤の個数を求める。

## API

`down_diagonal_ink_closures(black,mod)`。既存黒は1。空盤の完成は一通り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DownDiagonalInkClosures.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(down_diagonal_ink_closures({"10","00"},97)==2);
}
~~~
{% endraw %}

## 正当性

各列の黒は接尾区間になる。その最上行を x（全部白なら H）とすると、右列の最上行 y は y≤x+1 を満たす必要があり、逆にこの条件で右下閉包は十分。既知黒を含める上限も課し、前列 DP の接尾和で数える。

## 計算量・制約

時間 $O(HW+H+W)$、空間 $O(H)$。
