---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_50.cpp
    title: tests/sequence_transforms/range2_50.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorsPerWindowWordCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorsPerWindowWordCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoColorsPerWindowWordCount.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorsPerWindowWordCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorsPerWindowWordCount.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int two_colors_per_window_word_count(int n, int k, std::uint64_t colors)\
    \ {\n  using I = std::int64_t;\n  constexpr int mod = 998244353;\n  if (n < 0\
    \ || k <= 0) {\n    throw std::invalid_argument(\"invalid length\");\n  }\n  if\
    \ (n > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"\
    word too long\");\n  }\n  I c = I(colors % mod);\n  if (!n) {\n    return 1;\n\
    \  }\n  if (n < k || k <= 2) {\n    I p = c, r = 1;\n    for (int e = n; e; e\
    \ >>= 1) {\n      if (e & 1) {\n        r = r * p % mod;\n      }\n      p = p\
    \ * p % mod;\n    }\n    return int(r);\n  }\n  std::vector<I> dp(n + 1);\n  dp[1]\
    \ = c;\n  for (int length = 1; length < n; ++length) {\n    I uniform = length\
    \ <= k - 1 ? c : dp[length - k + 2];\n    dp[length + 1] = (2 * dp[length] + (c\
    \ + mod - 2) % mod * uniform) % mod;\n  }\n  return int(dp[n]);\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoColorsPerWindowWordCount.hpp
  requiredBy:
  - tests/sequence_transforms/range2_50.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoColorsPerWindowWordCount.hpp
layout: document
title: "\u9577\u3055K\u306E\u5168\u7A93\u3067\u9AD8\u3005\u4E8C\u8272\u3068\u306A\u308B\
  \u5F69\u8272\u3092\u6570\u3048\u308B"
---

$N$ 個の位置を $C$ 色のいずれかで塗る。長さ $K$ の各連続区間に現れる色数が 2 以下となる色列の数を求める。

## API

`eez::daily::two_colors_per_window_word_count(n,k,colors)`

答えを $998244353$ で割った値。 $K>N$ なら該当する窓はなく制限なし。$N=0$ の空列は 1 通り。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoColorsPerWindowWordCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(two_colors_per_window_word_count(3,3,3)==21);
}
~~~

## 成立する理由

$N\ge K$ なら、長さ $K$ 未満の各区間も二色以下でなければならない。合法な接頭辞の末尾 $K-1$ 位置が二色なら次はその二色だけ、単色なら何色でもよい。単色末尾を1文字に縮めるとその個数を過去の DP から得られる。

**関連問題：** [ABC279G](https://atcoder.jp/contests/abc279/tasks/abc279_g)
