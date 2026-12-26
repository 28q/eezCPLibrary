---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_07.cpp
    title: tests/sequence_transforms/range2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RewardedRunResetSequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewardedRunResetSequence.hpp
  bundledCode: "#line 2 \"daily/algorithm/RewardedRunResetSequence.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewardedRunResetSequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RewardedRunResetSequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ rewarded_run_reset_sequence(const std::vector<int> &a,\n                   \
    \                             const std::vector<int> &bonus) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<std::int64_t> d(n + 1);\n  for (int i = 0; i < n; ++i) {\n    auto\
    \ reset = *std::max_element(d.begin(), d.begin() + i + 1);\n    for (int j = i\
    \ + 1; j >= 1; --j) {\n      d[j] = d[j - 1] + a[i] + (static_cast<std::size_t>(j)\
    \ <= bonus.size() ? bonus[j - 1] : 0);\n    }\n    d[0] = reset;\n  }\n  return\
    \ *std::max_element(d.begin(), d.end());\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewardedRunResetSequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RewardedRunResetSequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ rewarded_run_reset_sequence(const std::vector<int> &a,\n                   \
    \                             const std::vector<int> &bonus) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<std::int64_t> d(n + 1);\n  for (int i = 0; i < n; ++i) {\n    auto\
    \ reset = *std::max_element(d.begin(), d.begin() + i + 1);\n    for (int j = i\
    \ + 1; j >= 1; --j) {\n      d[j] = d[j - 1] + a[i] + (static_cast<std::size_t>(j)\
    \ <= bonus.size() ? bonus[j - 1] : 0);\n    }\n    d[0] = reset;\n  }\n  return\
    \ *std::max_element(d.begin(), d.end());\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RewardedRunResetSequence.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RewardedRunResetSequence.hpp
layout: document
title: "\u70B9\u3054\u3068\u306E\u63A1\u7528\u5F97\u70B9\u3068\u9023\u7D9A\u9577\u306E\
  \u30DC\u30FC\u30CA\u30B9\u3067\u7DCF\u5F97\u70B9\u3092\u6700\u5927\u5316"
---

各時刻に採用またはリセットを一つ選ぶ。採用するとその時刻の得点と現在の連続採用長へのボーナスを得る。リセットは無得点で連続長を 0 にする。最大得点を求める。

## API

`eez::daily::rewarded_run_reset_sequence(reward, bonus)`

最大総得点。ボーナスは各連長に達するたびに発生する。 `bonus[j-1]` は連長 $j$ のボーナス。未指定の長さは 0。負得点も許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RewardedRunResetSequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(rewarded_run_reset_sequence({2,7,1,8,2,8},{0,10,1,0,5})==48);
}
~~~

## 成立する理由

次の得点は現在の連続採用長だけで決まり、それ以前の履歴は不要。採用は連長を一つ伸ばし、リセットは全ての長さの最大得点から連長 0 に移る。採用を長い状態から逆順に記録すれば一層のみで更新できる。

**関連問題：** [ABC261D](https://atcoder.jp/contests/abc261/tasks/abc261_d)
