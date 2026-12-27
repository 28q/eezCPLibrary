---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_25.cpp
    title: tests/sequence_transforms/range2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleRankSubsequenceCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleRankSubsequenceCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DivisibleRankSubsequenceCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleRankSubsequenceCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleRankSubsequenceCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> divisible_rank_subsequence_counts(const std::vector<int>\
    \ &a, int mod) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"invalid modulus\");\n  }\n  int n\
    \ = (int)a.size();\n  std::vector<int> dp(n + 1), low;\n  dp[0] = 1 % mod;\n \
    \ auto take = [&](int k) {\n    dp[k] = static_cast<int>((static_cast<std::int64_t>(dp[k])\
    \ + dp[k - 1]) % mod);\n  };\n  for (int i = 0; i < n; ++i) {\n    int v = a[i],\
    \ limit = i + 1;\n    if (v <= 0) {\n      throw std::invalid_argument(\"positive\
    \ entries required\");\n    }\n    if (static_cast<std::int64_t>(limit) * limit\
    \ <= v) {\n      for (int k = limit; k > 0; --k) {\n        if (v % k == 0) {\n\
    \          take(k);\n        }\n      }\n    } else {\n      low.clear();\n  \
    \    for (int d = 1; d <= v / d; ++d) {\n        if (v % d == 0) {\n         \
    \ int hi = v / d;\n          if (hi <= limit && hi != d) {\n            take(hi);\n\
    \          }\n          low.push_back(d);\n        }\n      }\n      for (auto\
    \ it = low.rbegin(); it != low.rend(); ++it) {\n        take(*it);\n      }\n\
    \    }\n  }\n  return dp;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DivisibleRankSubsequenceCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_25.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DivisibleRankSubsequenceCounts.hpp
layout: document
title: "\u6B8B\u3057\u305F\u5404\u5024\u304C\u305D\u306E\u9078\u629E\u9806\u4F4D\u3067\
  \u5272\u308A\u5207\u308C\u308B\u90E8\u5206\u5217\u3092\u6570\u3048\u308B"
---

整数列から一部を消し、残った列の第 $j$ 項が $j$ で割り切れるようにする。選ぶ元添字が異なる部分列を、長さ別に数える。

## API

`eez::daily::divisible_rank_subsequence_counts(a,mod)`

添字 $j$ に長さ $j$ の個数を格納。添字零は空部分列一通り（法で剰余）。 各入力値は正の int。法は任意の正の int で、素数でなくてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(\sum_i\min(i+1,\sqrt{A_i}))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DivisibleRankSubsequenceCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=divisible_rank_subsequence_counts({1,2,3},100); assert((v==std::vector<int>{1,3,1,1}));
}
~~~

## 成立する理由

今の値を末尾に置ける長さはその値の約数に限られる。各長さの通り数に、一つ短い通り数を降順に足す。短い接頭辞は順位を直接、小さい値は約数対を列挙して更新する。

**関連問題：** [CF1061C](https://codeforces.com/contest/1061/problem/C)
