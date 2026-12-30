---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_63.cpp
    title: tests/sequence_transforms/range2_63.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSponsoredHolidayBlock.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSponsoredHolidayBlock.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NeighborSponsoredHolidayBlock.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSponsoredHolidayBlock.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSponsoredHolidayBlock.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <array>\nnamespace\
    \ eez::daily {\nstruct SponsoredHolidayPlan {\n  std::int64_t cost = 0;\n  int\
    \ left = 0, end = 0;\n  std::vector<int> paid;\n};\ninline SponsoredHolidayPlan\
    \ neighbor_sponsored_holiday_block(const std::vector<int> &a, int k) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  const I inf = std::numeric_limits<I>::max() / 3;\n  int n = int(a.size());\n\
    \  if (k < 0 || k > n) {\n    throw std::invalid_argument(\"invalid K\");\n  }\n\
    \  for (int x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative\
    \ cost\");\n    }\n  }\n  if (!k) {\n    return {};\n  }\n  using M = std::array<std::array<I,\
    \ 2>, 2>;\n  M id = {{{0, inf}, {inf, 0}}};\n  auto op = [&](M l, M r) {\n   \
    \ M t{};\n    for (int i = 0; i < 2; ++i) {\n      for (int j = 0; j < 2; ++j)\
    \ {\n        t[i][j] = std::min({inf, r[i][0] + l[0][j], r[i][1] + l[1][j]});\n\
    \      }\n    }\n    return t;\n  };\n  std::vector<M> seg(2 * n, id);\n  for\
    \ (int i = 0; i < n; ++i) {\n    seg[n + i] = {{{a[i], a[i]}, {0, inf}}};\n  }\n\
    \  for (int i = n - 1; i > 0; --i) {\n    seg[i] = op(seg[2 * i], seg[2 * i +\
    \ 1]);\n  }\n  auto fold = [&](int l, int r) {\n    M x = id, y = id;\n    for\
    \ (l += n, r += n; l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n        x = op(x,\
    \ seg[l++]);\n      }\n      if (r & 1) {\n        y = op(seg[--r], y);\n    \
    \  }\n    }\n    return op(x, y);\n  };\n  SponsoredHolidayPlan res;\n  res.cost\
    \ = inf;\n  for (int t = k; t <= std::min(k + 1, n); ++t) {\n    for (int i =\
    \ 0; i + t <= n; ++i) {\n      I v = a[i] + fold(i + 1, i + t)[0][0];\n      if\
    \ (v < res.cost) {\n        res.cost = v;\n        res.left = i;\n        res.end\
    \ = i + t;\n      }\n    }\n  }\n  int len = res.end - res.left;\n  std::vector<I>\
    \ dp(len);\n  std::vector<int> parent(len, -1);\n  for (int i = 0; i < len; ++i)\
    \ {\n    int j = i - 1;\n    if (i >= 2 && dp[i - 2] < dp[j]) {\n      --j;\n\
    \    }\n    dp[i] = a[res.left + i] + (j < 0 ? 0 : dp[j]);\n    parent[i] = j;\n\
    \  }\n  for (int i = len - 1; i >= 0; i = parent[i]) {\n    res.paid.push_back(res.left\
    \ + i);\n  }\n  std::reverse(res.paid.begin(), res.paid.end());\n  return res;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NeighborSponsoredHolidayBlock.hpp
  requiredBy:
  - tests/sequence_transforms/range2_63.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborSponsoredHolidayBlock.hpp
layout: document
title: "\u9078\u629E\u70B9\u306E\u4E21\u96A3\u304C\u65E2\u9078\u629E\u306A\u3089\u8CBB\
  \u75280\u3068\u306A\u308B\u9023\u7D9A K \u70B9\u306E\u6700\u5C0F\u9078\u629E\u8CBB\
  \u7528"
---

各位置の選択費用があり、既に両隣が選択されている位置は費用0で追加できる。少なくとも K 点連続して選択されるようにする最小費用と有料選択位置を求める。

## API

`eez::daily::neighbor_sponsored_holiday_block(a,k)`

cost、対象の半開区間 left,end、購入する添字 paid。費用非負、0≤K≤N。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborSponsoredHolidayBlock.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(neighbor_sponsored_holiday_block({3,1,4,1,5},2).cost==2);
}
~~~

## 成立する理由

選ばれたブロックの両端は購入日で、購入日間の距離は2以下。先頭の購入日から長さ K に初めて届く購入日までなら長さは K か K+1。各範囲の最小値は、1日前か2日前の安い方を使う2状態 DP の min-plus 積で求められる。

**関連問題：** [ABC456F](https://atcoder.jp/contests/abc456/tasks/abc456_f)
