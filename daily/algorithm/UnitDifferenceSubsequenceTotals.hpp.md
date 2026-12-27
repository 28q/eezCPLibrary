---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_45.cpp
    title: tests/sequence_transforms/range2_45.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnitDifferenceSubsequenceTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitDifferenceSubsequenceTotals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UnitDifferenceSubsequenceTotals.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitDifferenceSubsequenceTotals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitDifferenceSubsequenceTotals.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct UnitDifferenceTotals {\n  int count, sum;\n};\ninline UnitDifferenceTotals\
    \ unit_difference_subsequence_totals(const std::vector<int> &a) {\n  using I =\
    \ std::int64_t;\n  constexpr I mod = 1000000007;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::map<I,\
    \ std::pair<I, I>> dp;\n  I cnt = 0, sum = 0;\n  for (I x : a) {\n    I ways =\
    \ 1, weight = 0;\n    for (I y : {x - 1, x + 1}) {\n      auto it = dp.find(y);\n\
    \      if (it != dp.end()) {\n        ways += it->second.first;\n        weight\
    \ += it->second.second;\n      }\n    }\n    ways %= mod;\n    weight = (weight\
    \ + ((x % mod + mod) % mod) * ways) % mod;\n    auto &z = dp[x];\n    z.first\
    \ = (z.first + ways) % mod;\n    z.second = (z.second + weight) % mod;\n    cnt\
    \ = (cnt + ways) % mod;\n    sum = (sum + weight) % mod;\n  }\n  return {int(cnt),\
    \ int(sum)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnitDifferenceSubsequenceTotals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_45.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnitDifferenceSubsequenceTotals.hpp
layout: document
title: "\u96A3\u63A5\u5024\u306E\u5DEE\u304C\u5E38\u306B1\u306E\u90E8\u5206\u5217\u306E\
  \u500B\u6570\u3068\u8981\u7D20\u7DCF\u548C"
---

整数列から添字を順序通りに選ぶ。隣り合う選択値の差の絶対値が常に 1 となる非空部分列について、個数と各部分列の要素和の総和を求める。

## API

`eez::daily::unit_difference_subsequence_totals(a)`

count と sum をいずれも $10^9+7$ で割った非負剰余として返す。 同じ値列でも添字が異なれば別に数える。負の入力や単点にも対応。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(D)$ 空間。$D$ は相異数。

## 使用例

~~~cpp
#include "daily/algorithm/UnitDifferenceSubsequenceTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=unit_difference_subsequence_totals({1,2,1}); assert(q.count==6 && q.sum==14);
}
~~~

## 成立する理由

新しい値 $x$ で終わる列は、単点または終端が $x-1,x+1$ の古い列を伸ばすものに限る。後者の旧要素和に、作った全列の個数の $x$ 倍を加える。

**関連問題：** [LC3351](https://leetcode.com/problems/sum-of-good-subsequences/)
