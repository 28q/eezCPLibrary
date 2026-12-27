---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_29.cpp
    title: tests/sequence_transforms/range2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ContainedSubsetSumSpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContainedSubsetSumSpectrum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ContainedSubsetSumSpectrum.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContainedSubsetSumSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ContainedSubsetSumSpectrum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> contained_subset_sum_spectrum(const std::vector<int> &a,\
    \ int limit,\n                                                      int mod =\
    \ 998244353) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n  }\n  if\
    \ (limit < 0) {\n    throw std::invalid_argument(\"negative bound\");\n  }\n \
    \ if (limit > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"\
    limit too large\");\n  }\n  std::vector<int> dp(limit + 1), out(dp);\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative weight\"\
    );\n    }\n    dp[0] = int((std::int64_t(dp[0]) + 1) % mod);\n    for (int j =\
    \ limit; j >= x; --j) {\n      dp[j] = int((std::int64_t(dp[j]) + dp[j - x]) %\
    \ mod);\n    }\n    for (int j = 0; j <= limit; ++j) {\n      out[j] = int((std::int64_t(out[j])\
    \ + dp[j]) % mod);\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ContainedSubsetSumSpectrum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_29.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ContainedSubsetSumSpectrum.hpp
layout: document
title: "\u5404\u90E8\u5206\u533A\u9593\u306B\u542B\u307E\u308C\u308B\u90E8\u5206\u96C6\
  \u5408\u3092\u7DCF\u548C\u5225\u306B\u6570\u3048\u308B"
---

非負整数列について、非空連続区間と、その区間内から選ぶ添字部分集合との組を数える。選んだ要素の総和が上限以下の各値に一致する組数を求める。

## API

`eez::daily::contained_subset_sum_spectrum(a,limit,mod)`

目標和ごとの組数を正の法で返す。空部分集合も許し、容器の区間や選択添字が違えば別に数える。 要素と上限は非負 int。総和上限 0・値 0 も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(S+1))$ 時間、$O(S+1)$ 空間（和の上限 $S$）。

## 使用例

~~~cpp
#include "daily/algorithm/ContainedSubsetSumSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=contained_subset_sum_spectrum({1,2},3,100); assert((p==std::vector<int>{3,2,2,1}));
}
~~~

## 成立する理由

各右端で終わる全区間の部分集合数をまとめて保つ。一つ前の右端の区間を延ばすか、新しく長さ 1 の区間を開始し、新しい要素を使うか使わないかを遷移する。各右端の値を出力に足す。

**関連問題：** [ABC159F](https://atcoder.jp/contests/abc159/tasks/abc159_f)
