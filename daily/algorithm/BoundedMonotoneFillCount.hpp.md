---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedMonotoneFillCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedMonotoneFillCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoundedMonotoneFillCount.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedMonotoneFillCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedMonotoneFillCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline int bounded_monotone_fill_count(const std::vector<std::pair<int, int>>\
    \ &a, int mod) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"invalid modulus\");\n  }\n  if (a.empty())\
    \ {\n    return 1 % mod;\n  }\n  int lo = a[0].first, hi = a[0].second;\n  for\
    \ (auto [x, y] : a) {\n    if (x > y) {\n      throw std::invalid_argument(\"\
    reversed band\");\n    }\n    lo = std::min(lo, x);\n    hi = std::max(hi, y);\n\
    \  }\n  auto width = std::int64_t(hi) - lo + 1;\n  if (width > 1000000) {\n  \
    \  throw std::length_error(\"value span too wide\");\n  }\n  std::vector<int>\
    \ dp(static_cast<std::size_t>(width));\n  dp[0] = 1 % mod;\n  for (auto [l, r]\
    \ : a) {\n    int pref = 0;\n    for (int j = 0; j < static_cast<int>(width);\
    \ ++j) {\n      pref = static_cast<int>((std::int64_t(pref) + dp[j]) % mod);\n\
    \      auto v = std::int64_t(lo) + j;\n      dp[j] = l <= v && v <= r ? pref :\
    \ 0;\n    }\n  }\n  int ans = 0;\n  for (int v : dp) {\n    ans = static_cast<int>((std::int64_t(ans)\
    \ + v) % mod);\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedMonotoneFillCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedMonotoneFillCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline int bounded_monotone_fill_count(const std::vector<std::pair<int, int>>\
    \ &a, int mod) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"invalid modulus\");\n  }\n  if (a.empty())\
    \ {\n    return 1 % mod;\n  }\n  int lo = a[0].first, hi = a[0].second;\n  for\
    \ (auto [x, y] : a) {\n    if (x > y) {\n      throw std::invalid_argument(\"\
    reversed band\");\n    }\n    lo = std::min(lo, x);\n    hi = std::max(hi, y);\n\
    \  }\n  auto width = std::int64_t(hi) - lo + 1;\n  if (width > 1000000) {\n  \
    \  throw std::length_error(\"value span too wide\");\n  }\n  std::vector<int>\
    \ dp(static_cast<std::size_t>(width));\n  dp[0] = 1 % mod;\n  for (auto [l, r]\
    \ : a) {\n    int pref = 0;\n    for (int j = 0; j < static_cast<int>(width);\
    \ ++j) {\n      pref = static_cast<int>((std::int64_t(pref) + dp[j]) % mod);\n\
    \      auto v = std::int64_t(lo) + j;\n      dp[j] = l <= v && v <= r ? pref :\
    \ 0;\n    }\n  }\n  int ans = 0;\n  for (int v : dp) {\n    ans = static_cast<int>((std::int64_t(ans)\
    \ + v) % mod);\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundedMonotoneFillCount.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedMonotoneFillCount.hpp
layout: document
title: "\u70B9\u3054\u3068\u306E\u8A31\u5BB9\u7BC4\u56F2\u3067\u975E\u6E1B\u5C11\u5217\
  \u306E\u88DC\u5B8C\u6570\u3092\u6C42\u3081\u308B"
---

各位置に許された整数の閉区間が与えられる。各位置から一つずつ選んで作る非減少列を数える。

## API

`eez::daily::bounded_monotone_fill_count(bands, mod)`

異なる完成列の個数を指定正整数で割った余り。 逆順の許容域または非正の法は `invalid_argument`。時間と記憶量のため全域幅 $R\le10^6$ を要し、超過は `length_error`。空列は一通り。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(NR)$、領域 $O(R)$。

## 使用例

~~~cpp
#include "daily/algorithm/BoundedMonotoneFillCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(bounded_monotone_fill_count({ {1,2},{1,2},{2,3} },100)==6);
}
~~~

## 成立する理由

最後に選んだ値が $v$ の接頭辞の個数は、その時点で $v$ が許可されていれば、直前の値が $v$ 以下である状態数の和になる。値に沿った累積和で一時刻の遷移全体を線形にできる。

**関連問題：** [ABC222D](https://atcoder.jp/contests/abc222/tasks/abc222_d)
