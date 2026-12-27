---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_44.cpp
    title: tests/sequence_transforms/range2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AverageSumPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AverageSumPartition.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AverageSumPartition.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AverageSumPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AverageSumPartition.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct AverageSumPartitionPlan {\n  long double score;\n  std::vector<int> cuts;\n\
    };\ninline AverageSumPartitionPlan average_sum_partition(const std::vector<int>\
    \ &a, int k,\n                                                     bool at_most\
    \ = false) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if ((n > 0 && k <= 0) || k < 0 || k > n) {\n    throw std::invalid_argument(\"\
    invalid part count\");\n  }\n  if (!n) {\n    return {0, {0}};\n  }\n  std::vector<I>\
    \ p(n + 1);\n  for (int i = 0; i < n; ++i) {\n    p[i + 1] = p[i] + a[i];\n  }\n\
    \  long double neg = -std::numeric_limits<long double>::infinity();\n  std::vector<long\
    \ double> dp(n + 1, neg);\n  dp[0] = 0;\n  std::vector<std::vector<int>> par(k\
    \ + 1, std::vector<int>(n + 1, -1));\n  long double best = neg;\n  int used =\
    \ 0;\n  for (int j = 1; j <= k; ++j) {\n    std::vector<long double> w(n + 1,\
    \ neg);\n    for (int r = j; r <= n; ++r) {\n      for (int l = j - 1; l < r;\
    \ ++l) {\n        long double z = dp[l] + static_cast<long double>(p[r] - p[l])\
    \ / (r - l);\n        if (z > w[r]) {\n          w[r] = z;\n          par[j][r]\
    \ = l;\n        }\n      }\n    }\n    dp.swap(w);\n    if ((at_most || j == k)\
    \ && dp[n] > best) {\n      best = dp[n];\n      used = j;\n    }\n  }\n  std::vector<int>\
    \ cuts{n};\n  for (int j = used; j > 0; --j) {\n    cuts.push_back(par[j][cuts.back()]);\n\
    \  }\n  std::reverse(cuts.begin(), cuts.end());\n  return {best, cuts};\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AverageSumPartition.hpp
  requiredBy:
  - tests/sequence_transforms/range2_44.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AverageSumPartition.hpp
layout: document
title: "\u533A\u9593\u5E73\u5747\u306E\u5408\u8A08\u3092\u6700\u5927\u306B\u3059\u308B\
  \u5206\u5272\u3092\u5FA9\u5143\u3059\u308B"
---

整数列を空でない連続区間に分割し、その区間平均の総和を最大化する。ちょうど $K$ 個、または高々 $K$ 個の条件を選べる。

## API

`eez::daily::average_sum_partition(values,k,at_most=false)`

最大の平均和と 0・N を含む分割境界を返す。負の値も許す。 非空では $1\le K\le N$。空入力は K=0 のみ。評価は long double で行い、近い値の順序は丸めに依存する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(KN^2)$ 時間、復元込み $O(KN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AverageSumPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=average_sum_partition({9,1,2,3,9},3); assert(q.score==20);
}
~~~

## 成立する理由

末尾区間の左端を試し、残りを一つ少ない区間数で最適に分割する。累積和で区間平均を定数時間にし、前状態の境界を記録して分割を戻す。

**関連問題：** [LC813](https://leetcode.com/problems/largest-sum-of-averages/)
