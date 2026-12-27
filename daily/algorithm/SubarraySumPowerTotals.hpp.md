---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_48.cpp
    title: tests/sequence_transforms/range2_48.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumPowerTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumPowerTotals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubarraySumPowerTotals.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumPowerTotals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumPowerTotals.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> subarray_sum_power_totals(const std::vector<int> &a, int\
    \ k) {\n  using I = std::int64_t;\n  constexpr I mod = 998244353;\n  if (k < 0)\
    \ {\n    throw std::invalid_argument(\"negative power\");\n  }\n  if (std::max<std::size_t>(a.size(),\
    \ std::size_t(k)) >\n      std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"dimension too large\");\n  }\n  std::vector<I>\
    \ choose(k + 1), old(k + 1), powers(k + 1);\n  choose[0] = 1;\n  for (int i =\
    \ 1; i <= k; ++i) {\n    for (int j = i; j; --j) {\n      choose[j] = (choose[j]\
    \ + choose[j - 1]) % mod;\n    }\n  }\n  old[0] = 1;\n  powers[0] = 1;\n  I s\
    \ = 0;\n  std::vector<int> out;\n  for (int x : a) {\n    s = (s + x % mod + mod)\
    \ % mod;\n    for (int j = 1; j <= k; ++j) {\n      powers[j] = powers[j - 1]\
    \ * s % mod;\n    }\n    I z = 0;\n    for (int j = 0; j <= k; ++j) {\n      I\
    \ c = choose[j] * powers[k - j] % mod * old[j] % mod;\n      z = (z + (j % 2 ?\
    \ mod - c : c)) % mod;\n    }\n    out.push_back(int(z));\n    for (int j = 0;\
    \ j <= k; ++j) {\n      old[j] = (old[j] + powers[j]) % mod;\n    }\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubarraySumPowerTotals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_48.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarraySumPowerTotals.hpp
layout: document
title: "\u3059\u3079\u3066\u306E\u533A\u9593\u548C\u306E\u6307\u5B9A\u51AA\u3092\u53F3\
  \u7AEF\u5225\u306B\u5408\u8A08\u3059\u308B"
---

整数列と非負整数 $K$ が与えられる。右端ごとに、そこまでの全非空連続区間の和の $K$ 乗を足した値を求める。

## API

`eez::daily::subarray_sum_power_totals(a,k)`

出力 [r] は右端 r を含む総和を $998244353$ で割った値。$K=0$ では各区間を 1 と数える。 負の値を許す。固定の小さい指数向け。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(K^2+N(K+1))$ 時間、出力以外に $O(K+1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarraySumPowerTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto t=subarray_sum_power_totals({1,2},2); assert(t==std::vector<int>({1,13}));
}
~~~

## 成立する理由

累積和 $P$ を用い $(P_{r+1}-P_l)^K$ を二項展開すると、各次数の過去の累積和の冪和だけで右端の全区間を評価できる。$P_{r+1}$ を評価に使った後で集計に追加する。

**関連問題：** [ABC399F](https://atcoder.jp/contests/abc399/tasks/abc399_f)
