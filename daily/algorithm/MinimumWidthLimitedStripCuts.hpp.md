---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_26.cpp
    title: tests/sequence_transforms/range2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWidthLimitedStripCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWidthLimitedStripCuts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MinimumWidthLimitedStripCuts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWidthLimitedStripCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWidthLimitedStripCuts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>> minimum_width_limited_strip_cuts(const\
    \ std::vector<int> &a,\n                                                     \
    \                   int min_length,\n                                        \
    \                                std::int64_t max_spread) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (min_length < 1 || max_spread\
    \ < 0) {\n    throw std::invalid_argument(\"invalid bounds\");\n  }\n  int n =\
    \ (int)a.size();\n  std::vector<int> dp(n + 1, n + 1), prev(n + 1, -1);\n  dp[0]\
    \ = 0;\n  std::deque<int> up, down, cut;\n  int l = 0;\n  for (int i = 0; i <\
    \ n; ++i) {\n    while (!up.empty() && a[up.back()] <= a[i]) {\n      up.pop_back();\n\
    \    }\n    while (!down.empty() && a[down.back()] >= a[i]) {\n      down.pop_back();\n\
    \    }\n    up.push_back(i);\n    down.push_back(i);\n    while (static_cast<std::int64_t>(a[up.front()])\
    \ - a[down.front()] > max_spread) {\n      if (up.front() == l) {\n        up.pop_front();\n\
    \      }\n      if (down.front() == l) {\n        down.pop_front();\n      }\n\
    \      ++l;\n    }\n    int j = i + 1 - min_length;\n    if (j >= l && dp[j] <=\
    \ n) {\n      while (!cut.empty() && dp[cut.back()] >= dp[j]) {\n        cut.pop_back();\n\
    \      }\n      cut.push_back(j);\n    }\n    while (!cut.empty() && cut.front()\
    \ < l) {\n      cut.pop_front();\n    }\n    if (!cut.empty()) {\n      prev[i\
    \ + 1] = cut.front();\n      dp[i + 1] = 1 + dp[cut.front()];\n    }\n  }\n  if\
    \ (dp[n] > n) {\n    return std::nullopt;\n  }\n  std::vector<int> out;\n  for\
    \ (int i = n; i > 0; i = prev[i]) {\n    out.push_back(i);\n  }\n  std::reverse(out.begin(),\
    \ out.end());\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumWidthLimitedStripCuts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_26.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumWidthLimitedStripCuts.hpp
layout: document
title: "\u9577\u3055\u4E0B\u9650\u3068\u5024\u5E45\u4E0A\u9650\u3092\u6E80\u305F\u3059\
  \u30D6\u30ED\u30C3\u30AF\u3078\u6700\u5C11\u672C\u6570\u3067\u5207\u308B"
---

列を非空連続区間に分割し、各区間の長さを $L$ 以上、最大値と最小値の差を $S$ 以下とする。必要な最少区間数と切れ目を求める。

## API

`eez::daily::minimum_width_limited_strip_cuts(a,min_length,max_spread)`

最適な各区間の直後の添字。不能なら nullopt。 $L>0$、$S\ge0$。空列の分割は零本。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumWidthLimitedStripCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=minimum_width_limited_strip_cuts({1,2,8,9},2,1); assert(p && (*p==std::vector<int>{2,4}));
}
~~~

## 成立する理由

窓の最大・最小を二つの両端キューで持ち、各右端で幅を守る最も左の始点を進める。長さ下限で決まる最も右の始点との間から、接頭辞の分割数が最小の位置を別の単調キューで選んで親にする。

**関連問題：** [CF487B](https://codeforces.com/contest/487/problem/B)
