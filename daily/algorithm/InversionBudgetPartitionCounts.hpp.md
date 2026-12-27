---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_47.cpp
    title: tests/sequence_transforms/range2_47.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/InversionBudgetPartitionCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InversionBudgetPartitionCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/InversionBudgetPartitionCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InversionBudgetPartitionCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/InversionBudgetPartitionCounts.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<int> inversion_budget_partition_counts(const\
    \ std::vector<int> &a,\n                                                     \
    \     std::int64_t limit) {\n  using I = std::int64_t;\n  constexpr int mod =\
    \ 1000000007;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() /\
    \ 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (limit\
    \ < 0) {\n    throw std::invalid_argument(\"negative inversion limit\");\n  }\n\
    \  int n = int(a.size());\n  auto keys = a;\n  std::sort(keys.begin(), keys.end());\n\
    \  keys.erase(std::unique(keys.begin(), keys.end()), keys.end());\n  std::vector<int>\
    \ rank;\n  for (int v : a) {\n    rank.push_back(int(std::lower_bound(keys.begin(),\
    \ keys.end(), v) - keys.begin()));\n  }\n  FenwickTree<int> fw(keys.size());\n\
    \  std::vector<int> dp(n + 1), pref(n + 2);\n  dp[0] = 1;\n  pref[1] = 1;\n  int\
    \ l = 0;\n  I inv = 0;\n  for (int r = 0; r < n; ++r) {\n    inv += r - l - fw.prefix_sum(rank[r]\
    \ + 1);\n    fw.add(rank[r], 1);\n    while (inv > limit) {\n      int x = rank[l++];\n\
    \      fw.add(x, -1);\n      inv -= fw.prefix_sum(x);\n    }\n    int z = pref[r\
    \ + 1] - pref[l];\n    if (z < 0) {\n      z += mod;\n    }\n    dp[r + 1] = z;\n\
    \    pref[r + 2] = int((I(pref[r + 1]) + z) % mod);\n  }\n  return dp;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/InversionBudgetPartitionCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_47.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/InversionBudgetPartitionCounts.hpp
layout: document
title: "\u5404\u533A\u9593\u306E\u8EE2\u5012\u6570\u306B\u4E0A\u9650\u3092\u8A2D\u3051\
  \u305F\u5206\u5272\u3092\u6570\u3048\u308B"
---

整数列を非空の連続区間に分割し、各区間内の転倒数を $K$ 以下にする。各接頭辞について分割の個数を求める。

## API

`eez::daily::inversion_budget_partition_counts(a,k)`

結果の添字 i は先頭 i 項の分割数で、法は $10^9+7$。空の接頭辞は 1 通り。 転倒は左の要素が右より厳密に大きいペア。$K\ge0$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/InversionBudgetPartitionCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=inversion_budget_partition_counts({3,1,2},0); assert(q==std::vector<int>({1,1,1,2}));
}
~~~

## 成立する理由

右端を進めながら Fenwick 木で新しい転倒数を足し、上限を超えたら左端の要素を除く。合法な最終区間の左端は連続するので、過去の分割数の累積和の差が漸化式になる。

**関連問題：** [典型90 089](https://atcoder.jp/contests/typical90/tasks/typical90_ck)
