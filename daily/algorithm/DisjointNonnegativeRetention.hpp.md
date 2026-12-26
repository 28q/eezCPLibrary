---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_21.cpp
    title: tests/sequence_transforms/range2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointNonnegativeRetention.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointNonnegativeRetention.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DisjointNonnegativeRetention.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointNonnegativeRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointNonnegativeRetention.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct NonnegativeRetentionPlan {\n  int kept = 0;\n  std::vector<std::pair<int,\
    \ int>> blocks;\n};\ninline NonnegativeRetentionPlan disjoint_nonnegative_retention(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  using P = std::pair<int, int>;\n  int n = (int)a.size();\n\
    \  std::vector<I> s(n + 1);\n  for (int i = 0; i < n; ++i) {\n    s[i + 1] = s[i]\
    \ + a[i];\n  }\n  auto keys = s;\n  std::sort(keys.begin(), keys.end());\n  keys.erase(std::unique(keys.begin(),\
    \ keys.end()), keys.end());\n  const P none{std::numeric_limits<int>::min(), -1};\n\
    \  std::vector<P> bit(keys.size() + 1, none);\n  std::vector<int> dp(n + 1), from(n\
    \ + 1, -1);\n  for (int i = 0; i <= n; ++i) {\n    int k = (int)(std::lower_bound(keys.begin(),\
    \ keys.end(), s[i]) - keys.begin()) + 1;\n    P best = none;\n    for (int j =\
    \ k; j; j -= j & -j) {\n      best = std::max(best, bit[j]);\n    }\n    if (i)\
    \ {\n      dp[i] = dp[i - 1];\n      if (best.second >= 0 && best.first + i >\
    \ dp[i]) {\n        dp[i] = best.first + i;\n        from[i] = best.second;\n\
    \      }\n    }\n    P state{dp[i] - i, i};\n    for (std::size_t j = k; j < bit.size();\
    \ j += j & -j) {\n      bit[j] = std::max(bit[j], state);\n    }\n  }\n  NonnegativeRetentionPlan\
    \ out;\n  out.kept = dp[n];\n  for (int i = n; i > 0;) {\n    int j = from[i];\n\
    \    if (j < 0) {\n      --i;\n    } else {\n      out.blocks.emplace_back(j,\
    \ i);\n      i = j;\n    }\n  }\n  std::reverse(out.blocks.begin(), out.blocks.end());\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisjointNonnegativeRetention.hpp
  requiredBy:
  - tests/sequence_transforms/range2_21.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointNonnegativeRetention.hpp
layout: document
title: "\u548C\u304C\u975E\u8CA0\u306E\u533A\u9593\u3060\u3051\u3092\u6B8B\u3057\u3066\
  \u4FDD\u6301\u70B9\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列から互いに重ならない連続区間を選ぶ。各区間の和が零以上という条件で、残る要素の総数を最大化する。

## API

`eez::daily::disjoint_nonnegative_retention(a)`

保持点数と、それを達成する0始まり半開区間の列。 空集合を許す。隣接する選択区間は別々でも連結してもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DisjointNonnegativeRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=disjoint_nonnegative_retention({1,-10,2}); assert(p.kept==2);
}
~~~

## 成立する理由

累積和を $S$ とすると $[j,i)$ を足せる条件は $S_j\le S_i$。得点は $i+\mathrm{dp}_j-j$ となる。累積和順の木に復元添字付き最大値を登録し、不採用の選択肢と比較する。

**関連問題：** [CF1788E](https://codeforces.com/contest/1788/problem/E)
