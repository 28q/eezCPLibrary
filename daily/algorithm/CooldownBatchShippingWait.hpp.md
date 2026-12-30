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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CooldownBatchShippingWait.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CooldownBatchShippingWait.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CooldownBatchShippingWait.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CooldownBatchShippingWait.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CooldownBatchShippingWait.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::int64_t cooldown_batch_shipping_wait(const std::vector<std::int64_t>\
    \ &a, int k,\n                                                 int gap) {\n  if\
    \ (k <= 0 || gap < 0 || !std::is_sorted(a.begin(), a.end())) {\n    throw std::invalid_argument(\"\
    invalid dispatch input\");\n  }\n  if (!a.empty() && (a.front() < -1000000000000LL\
    \ || a.back() > 1000000000000LL)) {\n    throw std::out_of_range(\"arrival timestamp\
    \ out of range\");\n  }\n  if (a.empty() || !gap) {\n    return 0;\n  }\n  if\
    \ (a.size() > 250) {\n    throw std::length_error(\"exact shipping DP supports\
    \ 250 orders\");\n  }\n  using I = std::int64_t;\n  int n = (int)a.size();\n \
    \ std::vector<I> time, p(n + 1), v(n);\n  for (int i = 0; i < n; ++i) {\n    v[i]\
    \ = I(a[i]) - a[0];\n    p[i + 1] = p[i] + v[i];\n    for (int j = 0; j < n; ++j)\
    \ {\n      time.push_back(v[i] + I(j) * gap);\n    }\n  }\n  std::sort(time.begin(),\
    \ time.end());\n  time.erase(std::unique(time.begin(), time.end()), time.end());\n\
    \  int D = (int)time.size();\n  const I inf = std::numeric_limits<I>::max() /\
    \ 4;\n  std::vector<std::vector<I>> dp(D + 1, std::vector<I>(n + 1, inf));\n \
    \ dp[0][0] = 0;\n  int h = 0;\n  for (int row = 1; row <= D; ++row) {\n    I t\
    \ = time[row - 1];\n    while (h < row - 1 && time[h] <= t - gap) {\n      ++h;\n\
    \    }\n    dp[row] = dp[row - 1];\n    std::deque<int> q;\n    auto key = [&](int\
    \ s) { return dp[h][s] - I(s) * t + p[s]; };\n    for (int j = 1; j <= n && v[j\
    \ - 1] <= t; ++j) {\n      int s = j - 1;\n      while (!q.empty() && q.front()\
    \ < j - k) {\n        q.pop_front();\n      }\n      if (dp[h][s] != inf) {\n\
    \        while (!q.empty() && key(q.back()) >= key(s)) {\n          q.pop_back();\n\
    \        }\n        q.push_back(s);\n      }\n      if (!q.empty()) {\n      \
    \  dp[row][j] = std::min(dp[row][j], I(j) * t - p[j] + key(q.front()));\n    \
    \  }\n    }\n  }\n  return dp[D][n];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CooldownBatchShippingWait.hpp
  requiredBy:
  - tests/sequence_transforms/range2_36.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CooldownBatchShippingWait.hpp
layout: document
title: "\u767A\u751F\u6642\u523B\u4ED8\u304D\u8981\u7D20\u3092\u51E6\u7406\u9593\u9694\
  \u30FB\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u3067\u51E6\u7406\u3059\u308B\u7DCF\u5F85\
  \u3061\u6642\u9593\u6700\u5C0F\u5316"
---

発注時刻が昇順の注文列が与えられる。一度に最大 $K$ 件を発送し、次の発送まで最低 $X$ 時間待つ。総待ち時間の最小値を求める。

## API

`eez::daily::cooldown_batch_shipping_wait(arrivals,k,gap)`

最小総待ち時間を int64_t で返す。発送時刻は注文到着時刻より遅くてもよい。 $K>0$、$X\ge0$、到着時刻は $[-10^{12},10^{12}]$ の 64 bit 整数とし、昇順・同時到着を許す。厳密な時刻 DP の実装範囲は $N\le250$（超過は length_error）。

**計算量：** 候補時刻数を $D=O(N^2)$ として $O(ND+N^2\log N)$ 時間、$O(ND)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CooldownBatchShippingWait.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(cooldown_batch_shipping_wait({1,2,4},2,3)==2);
}
~~~

## 成立する理由

同じ発送日に割り当てる注文は到着順にまとめられる。各便を可能な限り早く出せば、候補日は到着日＋発送間隔の整数倍だけ。締切時刻・処理個数の DP で、前便を間隔以前の候補日から選び、積載上限内の前処理数の最小を deque で管理する。

**関連問題：** [ABC374F](https://atcoder.jp/contests/abc374/tasks/abc374_f)
