---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_36.cpp
    title: tests/sequence_transforms/range2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedThreeTeamTransfers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedThreeTeamTransfers.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BalancedThreeTeamTransfers.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedThreeTeamTransfers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedThreeTeamTransfers.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<int> balanced_three_team_transfers(const\
    \ std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  I total = 0;\n  int high = 0;\n  for (auto [t, w] : a) {\n\
    \    if (t < 0 || t >= 3 || w < 0) {\n      throw std::invalid_argument(\"invalid\
    \ roster\");\n    }\n    total += w;\n    high = std::max(high, w);\n  }\n  if\
    \ (total % 3 || high > total / 3) {\n    return std::nullopt;\n  }\n  if (total\
    \ / 3 > 2000) {\n    throw std::length_error(\"team target beyond dense DP domain\"\
    );\n  }\n  int S = int(total / 3), size = S + 1, inf = int(a.size()) + 1;\n  std::vector<int>\
    \ dp(size * size, inf);\n  dp[0] = 0;\n  int sum = 0;\n  for (auto [old, w] :\
    \ a) {\n    std::vector<int> next(dp.size(), inf);\n    for (int l = 0; l <= S;\
    \ ++l) {\n      for (int r = 0; r <= S; ++r) {\n        int k = l * size + r,\
    \ v = dp[k];\n        if (v == inf) {\n          continue;\n        }\n      \
    \  if (l + w <= S) {\n          next[k + w * size] = std::min(next[k + w * size],\
    \ v + (old != 0));\n        }\n        if (r + w <= S) {\n          next[k + w]\
    \ = std::min(next[k + w], v + (old != 1));\n        }\n        if (sum - l - r\
    \ + w <= S) {\n          next[k] = std::min(next[k], v + (old != 2));\n      \
    \  }\n      }\n    }\n    sum += w;\n    dp.swap(next);\n  }\n  return dp.back()\
    \ == inf ? std::optional<int>{} : std::optional<int>{dp.back()};\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedThreeTeamTransfers.hpp
  requiredBy:
  - tests/sequence_transforms/range2_36.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedThreeTeamTransfers.hpp
layout: document
title: "\u91CD\u307F\u5408\u8A08\u3092\u4E09\u30C1\u30FC\u30E0\u3067\u63C3\u3048\u308B\
  \u6700\u5C11\u79FB\u7C4D\u6570"
---

各人の元チームと非負整数の強さが与えられる。一人を他チームへ動かす費用を 1 として、三チームの強さの総和を等しくする最少移籍人数を求める。

## API

`eez::daily::balanced_three_team_transfers(roster)`

最少移籍人数。不可能なら nullopt。 元チームは 0,1,2。実装する目標の一チーム合計は 2000 以下。上限超過は不可能とは区別し length_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(S+1)^2)$ 時間、$O((S+1)^2)$ 空間。$S$ は目標チーム和。

## 使用例

~~~cpp
#include "daily/algorithm/BalancedThreeTeamTransfers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(balanced_three_team_transfers({ {0,1},{0,1},{1,1} })==1);
}
~~~

## 成立する理由

全強さが 3 で割れなければ不可能。最初の二チームの途中合計を状態にすれば、三番目は処理済み総和との差で一意に決まる。各人を三通りに配属し、元と異なるときだけ費用を足す。

**関連問題：** [ABC375E](https://atcoder.jp/contests/abc375/tasks/abc375_e)
