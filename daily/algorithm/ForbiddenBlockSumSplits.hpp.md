---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_13.cpp
    title: tests/sequence_transforms/range2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenBlockSumSplits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenBlockSumSplits.hpp
  bundledCode: "#line 2 \"daily/algorithm/ForbiddenBlockSumSplits.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenBlockSumSplits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenBlockSumSplits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline int forbidden_block_sum_splits(const std::vector<int> &a, std::vector<int>\
    \ forbidden,\n                                      int mod) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (mod <= 0) {\n    throw\
    \ std::invalid_argument(\"nonpositive modulus\");\n  }\n  std::sort(forbidden.begin(),\
    \ forbidden.end());\n  forbidden.erase(std::unique(forbidden.begin(), forbidden.end()),\
    \ forbidden.end());\n  std::map<std::int64_t, int> groups{{0, 1 % mod}};\n  std::int64_t\
    \ sum = 0;\n  int all = 1 % mod, ways = all;\n  for (int x : a) {\n    sum +=\
    \ x;\n    ways = all;\n    for (int f : forbidden) {\n      auto it = groups.find(sum\
    \ - f);\n      if (it != groups.end()) {\n        ways -= it->second;\n      \
    \  if (ways < 0) {\n          ways += mod;\n        }\n      }\n    }\n    auto\
    \ &curr = groups[sum];\n    curr = (int)((std::int64_t(curr) + ways) % mod);\n\
    \    all = (int)((std::int64_t(all) + ways) % mod);\n  }\n  return ways;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenBlockSumSplits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenBlockSumSplits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline int forbidden_block_sum_splits(const std::vector<int> &a, std::vector<int>\
    \ forbidden,\n                                      int mod) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (mod <= 0) {\n    throw\
    \ std::invalid_argument(\"nonpositive modulus\");\n  }\n  std::sort(forbidden.begin(),\
    \ forbidden.end());\n  forbidden.erase(std::unique(forbidden.begin(), forbidden.end()),\
    \ forbidden.end());\n  std::map<std::int64_t, int> groups{{0, 1 % mod}};\n  std::int64_t\
    \ sum = 0;\n  int all = 1 % mod, ways = all;\n  for (int x : a) {\n    sum +=\
    \ x;\n    ways = all;\n    for (int f : forbidden) {\n      auto it = groups.find(sum\
    \ - f);\n      if (it != groups.end()) {\n        ways -= it->second;\n      \
    \  if (ways < 0) {\n          ways += mod;\n        }\n      }\n    }\n    auto\
    \ &curr = groups[sum];\n    curr = (int)((std::int64_t(curr) + ways) % mod);\n\
    \    all = (int)((std::int64_t(all) + ways) % mod);\n  }\n  return ways;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForbiddenBlockSumSplits.hpp
  requiredBy:
  - tests/sequence_transforms/range2_13.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForbiddenBlockSumSplits.hpp
layout: document
title: "\u7981\u6B62\u548C\u306E\u533A\u9593\u3092\u4F5C\u3089\u306A\u3044\u5206\u5272\
  \u306E\u901A\u308A\u6570\u3092\u6C42\u3081\u308B"
---

整数列を任意個数の非空な連続区間に分割する。どの区間和も指定された禁止集合に含まれない分割の個数を求める。

## API

`eez::daily::forbidden_block_sum_splits(a,forbidden,mod)`

指定した正の整数を法とする分割数。空列の空分割は一通り。 負数と非素数法、空の禁止集合を許す。禁止値の重複は一度だけ扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(K\log(K+2)+N(F+1)\log(N+2))$ 時間、$O(N+K)$ 空間。$K$ は禁止値の入力個数、$F$ は異なる禁止値数。

## 使用例

~~~cpp
#include "daily/algorithm/ForbiddenBlockSumSplits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(forbidden_block_sum_splits({1,1,1},{2},100)==2);
}
~~~

## 成立する理由

最後の区間の直前を全ての区切り位置から選ぶ。累積和が「現在の累積和から各禁止値を引いたもの」に等しい場合だけを、累積和別の分割数から引く。

**関連問題：** [ABC370E](https://atcoder.jp/contests/abc370/tasks/abc370_e)
