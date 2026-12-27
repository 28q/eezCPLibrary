---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_25.cpp
    title: tests/sequence_transforms/range2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdditiveJumpExitBatches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdditiveJumpExitBatches.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdditiveJumpExitBatches.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdditiveJumpExitBatches.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdditiveJumpExitBatches.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct OffsetJumpExit {\n  int count = 0, last = -1;\n};\ninline\
    \ std::vector<OffsetJumpExit>\nadditive_jump_exit_batches(const std::vector<int>\
    \ &a,\n                           const std::vector<std::pair<int, int>> &queries)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (queries.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many queries\");\n  }\n  for (int x : a) {\n    if (x\
    \ <= 0) {\n      throw std::invalid_argument(\"nonpositive step\");\n    }\n \
    \ }\n  int n = (int)a.size(), b = 1;\n  while (static_cast<std::int64_t>(b) *\
    \ b < n) {\n    ++b;\n  }\n  std::vector<std::vector<int>> bucket(b);\n  std::vector<OffsetJumpExit>\
    \ out(queries.size()), dp(n);\n  for (int j = 0; j < (int)queries.size(); ++j)\
    \ {\n    auto [s, k] = queries[j];\n    if (s < 0 || s >= n || k < 0) {\n    \
    \  throw std::invalid_argument(\"invalid start or offset\");\n    }\n    if (k\
    \ < b) {\n      bucket[k].push_back(j);\n    } else {\n      for (std::int64_t\
    \ i = s; i < n; i += static_cast<std::int64_t>(a[static_cast<int>(i)]) + k) {\n\
    \        ++out[j].count;\n        out[j].last = static_cast<int>(i);\n      }\n\
    \    }\n  }\n  for (int k = 0; k < b; ++k) {\n    if (!bucket[k].empty()) {\n\
    \      for (int i = n - 1; i >= 0; --i) {\n        std::int64_t j = static_cast<std::int64_t>(i)\
    \ + a[i] + k;\n        dp[i] = j >= n ? OffsetJumpExit{1, i}\n               \
    \        : OffsetJumpExit{1 + dp[static_cast<int>(j)].count,\n               \
    \                         dp[static_cast<int>(j)].last};\n      }\n      for (int\
    \ j : bucket[k]) {\n        out[j] = dp[queries[j].first];\n      }\n    }\n \
    \ }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdditiveJumpExitBatches.hpp
  requiredBy:
  - tests/sequence_transforms/range2_25.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdditiveJumpExitBatches.hpp
layout: document
title: "\u554F\u3044\u5408\u308F\u305B\u3054\u3068\u306B\u5168\u8DF3\u8E8D\u5E45\u3078\
  \u5B9A\u6570\u3092\u8DB3\u3057\u5217\u5916\u306B\u51FA\u308B\u307E\u3067\u3092\u6C42\
  \u3081\u308B"
---

正の歩幅を持つ列で、問い合わせごとに開始点と非負の補正 $k$ を受け取る。位置 $i$ から $i+A_i+k$ へ繰り返し飛び、列外へ出るまでの回数を求める。

## API

`eez::daily::additive_jump_exit_batches(a,queries)`

各問い合わせの回数と最後に踏む列内の位置。 開始点は0始まり。問い合わせ以外では列を変更しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\sqrt N)$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdditiveJumpExitBatches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=additive_jump_exit_batches({1,2,1,1},{ {0,0},{0,2} }); assert(q[0].count==3 && q[1].last==3);
}
~~~

## 成立する理由

補正が平方根以上なら回数そのものが平方根以下。同じ小補正をまとめ、右から全位置の遷移結果を一度だけ計算する。同じ作業領域を補正ごとに再利用する。

**関連問題：** [CF797E](https://codeforces.com/contest/797/problem/E)
