---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_37.cpp
    title: tests/sequence_transforms/range2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalStepWalkCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalStepWalkCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IntervalStepWalkCounts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalStepWalkCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalStepWalkCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> interval_step_walk_counts(int n, std::vector<std::pair<int,\
    \ int>> ranges,\n                                                  int mod = 998244353)\
    \ {\n  if (n < 0 || mod <= 0) {\n    throw std::invalid_argument(\"invalid walk\
    \ domain\");\n  }\n  if (n > std::numeric_limits<int>::max() / 2 ||\n      ranges.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    walk too large\");\n  }\n  std::sort(ranges.begin(), ranges.end());\n  std::vector<std::pair<int,\
    \ int>> a;\n  for (auto [l, r] : ranges) {\n    if (l <= 0 || r < l) {\n     \
    \ throw std::invalid_argument(\"invalid jump interval\");\n    }\n    if (a.empty()\
    \ || std::int64_t(a.back().second) + 1 < l) {\n      a.emplace_back(l, r);\n \
    \   } else {\n      a.back().second = std::max(a.back().second, r);\n    }\n \
    \ }\n  std::vector<int> dp(n), p(n + 1);\n  for (int i = 0; i < n; ++i) {\n  \
    \  std::int64_t v = (i == 0);\n    for (auto [l, r] : a) {\n      if (i < l) {\n\
    \        break;\n      }\n      v = (v + p[i - l + 1] - p[std::max(0, i - r)]\
    \ + mod) % mod;\n    }\n    dp[i] = int(v % mod);\n    p[i + 1] = int((std::int64_t(p[i])\
    \ + dp[i]) % mod);\n  }\n  return dp;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IntervalStepWalkCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_37.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalStepWalkCounts.hpp
layout: document
title: "\u6B69\u5E45\u306E\u96C6\u5408\u3092\u533A\u9593\u3067\u6307\u5B9A\u3057\u3066\
  \u5404\u4F4D\u7F6E\u3078\u306E\u7D4C\u8DEF\u6570\u3092\u6570\u3048\u308B"
---

許可する正の整数歩幅が閉区間の和集合で与えられる。位置 0 から右向きに進み、各位置 $i$ に着く歩幅列の個数を求める。

## API

`eez::daily::interval_step_walk_counts(n,ranges,mod=998244353)`

位置 $0,\ldots,N-1$ への経路数を法 $M$ で返す。重なる区間は一度だけ数える。 $N\ge0,M>0$。歩幅区間の端は正で左端以下に右端を置かない。位置 0 の空経路を含む。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $K$ 区間の併合が $O(K\log K)$、併合後 $J$ 区間の DP が $O(N(J+1))$ 時間。空間 $O(N+K)$。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalStepWalkCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=interval_step_walk_counts(5,{ {1,1},{3,4} }); assert(v.back()==4);
}
~~~

## 成立する理由

最後の歩幅を一つ固定すると遷移元は連続範囲になる。到達数の累積和で区間ごとの寄与を定数時間で加える。重複歩幅は先に併合する。

**関連問題：** [ABC179D](https://atcoder.jp/contests/abc179/tasks/abc179_d)
