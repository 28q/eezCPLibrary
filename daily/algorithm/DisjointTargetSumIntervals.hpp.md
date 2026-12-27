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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointTargetSumIntervals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointTargetSumIntervals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DisjointTargetSumIntervals.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointTargetSumIntervals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointTargetSumIntervals.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<std::pair<int, int>> disjoint_target_sum_intervals(const\
    \ std::vector<int> &a,\n                                                     \
    \                 std::int64_t target) {\n  using I = std::int64_t;\n  if (a.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    sequence too long\");\n  }\n  std::vector<std::pair<int, int>> out;\n  std::map<I,\
    \ int> pre{{0, 0}};\n  I sum = 0;\n  for (int i = 0; i < int(a.size()); ++i) {\n\
    \    sum += a[i];\n    if (!(target > 0 && sum < std::numeric_limits<I>::min()\
    \ + target) &&\n        !(target < 0 && sum > std::numeric_limits<I>::max() +\
    \ target)) {\n      auto p = pre.find(sum - target);\n      if (p != pre.end())\
    \ {\n        out.emplace_back(p->second, i + 1);\n        pre.clear();\n     \
    \ }\n    }\n    pre.emplace(sum, i + 1);\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisjointTargetSumIntervals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_44.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointTargetSumIntervals.hpp
layout: document
title: "\u548C\u304C\u3061\u3087\u3046\u3069\u76EE\u6A19\u306E\u4E92\u3044\u306B\u7D20\
  \u306A\u533A\u9593\u3092\u6700\u5927\u500B\u6570\u9078\u3076"
---

符号付き整数列から、指定した和になる非空連続区間を重ならないように最大個数選ぶ。

## API

`eez::daily::disjoint_target_sum_intervals(values,target)`

左から並ぶ 0 始まり半開区間を返す。区間同士の隣接を許す。 目標和は int64_t。長さ 0 の区間は、目標が 0 でも選ばない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DisjointTargetSumIntervals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=disjoint_target_sum_intervals({1,1,1,1,1},2); assert(q.size()==2);
}
~~~

## 成立する理由

候補区間を列挙する代わりに、直前の採用区間以降の累積和を保持する。終点を左から見て最初に目標を作れた区間を採ると、以降に残る選択肢が最も広い。

**関連問題：** [LC1546](https://leetcode.com/problems/maximum-number-of-non-overlapping-subarrays-with-sum-equals-target/)
