---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_23.cpp
    title: tests/sequence_transforms/range2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingWeightedSubarrayChain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingWeightedSubarrayChain.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingWeightedSubarrayChain.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingWeightedSubarrayChain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingWeightedSubarrayChain.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::int64_t alternating_weighted_subarray_chain(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  if (k < 0 || k > (int)a.size()) {\n    throw std::invalid_argument(\"\
    invalid number of segments\");\n  }\n  if (!k) {\n    return 0;\n  }\n  I cap\
    \ = std::numeric_limits<I>::max() / k;\n  for (I x : a) {\n    I v = x < 0 ? -x\
    \ : x;\n    if (v > cap) {\n      throw std::overflow_error(\"weighted absolute\
    \ sum\");\n    }\n    cap -= v;\n  }\n  constexpr I dead = std::numeric_limits<I>::min();\n\
    \  std::vector<I> stop(k + 1, dead), best(k + 1, dead);\n  best[0] = 0;\n  int\
    \ i = 0;\n  for (I x : a) {\n    ++i;\n    for (int j = std::min(k, i); j > 0;\
    \ --j) {\n      I v = std::max(stop[j], best[j - 1]);\n      if (v != dead) {\n\
    \        I w = (j % 2 ? 1 : -1) * (k - j + 1);\n        stop[j] = v + x * w;\n\
    \        best[j] = std::max(best[j], stop[j]);\n      }\n    }\n  }\n  return\
    \ best[k];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingWeightedSubarrayChain.hpp
  requiredBy:
  - tests/sequence_transforms/range2_23.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingWeightedSubarrayChain.hpp
layout: document
title: "\u4EA4\u4E92\u306E\u7B26\u53F7\u3068\u9013\u6E1B\u91CD\u307F\u3067\u4E92\u3044\
  \u306B\u91CD\u306A\u3089\u306A\u3044\u9023\u7D9A\u533A\u9593\u3092\u9078\u3076"
---

整数列から左順にちょうど $K$ 個の非空区間を残す。第 $j$ 区間の和に $(-1)^{j-1}(K-j+1)$ を掛け、その合計を最大化する。

## API

`eez::daily::alternating_weighted_subarray_chain(a,k)`

得点の最大値。区間は隣接してよい。 $0\le K\le N$。偶数個にも対応。$K\sum\lvert A_i\rvert$ が INT64_MAX 以下（超過は overflow_error）。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NK)$ 時間、$O(K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingWeightedSubarrayChain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(alternating_weighted_subarray_chain({1,2,3,-1,2},3)==22);
}
~~~

## 成立する理由

最後の区間数ごとに、現在点で閉じる最適値と過去全体の最適値を分ける。現在の区間を一つ延ばすか、直前の区間数の最適解の後ろに新しい区間を始めるかを選ぶ。

**関連問題：** [LC3077](https://leetcode.com/problems/maximum-strength-of-k-disjoint-subarrays/)
