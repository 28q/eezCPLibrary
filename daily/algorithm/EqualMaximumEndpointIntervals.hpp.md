---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_45.cpp
    title: tests/sequence_transforms/range2_45.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualMaximumEndpointIntervals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualMaximumEndpointIntervals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualMaximumEndpointIntervals.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualMaximumEndpointIntervals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualMaximumEndpointIntervals.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> equal_maximum_endpoint_intervals(const std::vector<int>\
    \ &a) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<std::pair<int,\
    \ int>> st;\n  std::vector<int> out;\n  out.reserve(a.size());\n  for (int x :\
    \ a) {\n    while (!st.empty() && st.back().first < x) {\n      st.pop_back();\n\
    \    }\n    if (st.empty() || st.back().first != x) {\n      st.emplace_back(x,\
    \ 0);\n    }\n    out.push_back(++st.back().second);\n  }\n  return out;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualMaximumEndpointIntervals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_45.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualMaximumEndpointIntervals.hpp
layout: document
title: "\u4E21\u7AEF\u306E\u5024\u304C\u3068\u3082\u306B\u533A\u9593\u6700\u5927\u3068\
  \u306A\u308B\u533A\u9593\u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
---

整数列に対し、左右の端点がともに区間の最大値である連続区間の個数を、右端ごとに求める。

## API

`eez::daily::equal_maximum_endpoint_intervals(a)`

右端を含む長さ 1 の区間も数える。総数は出力列の 64 ビット和。 等しい最大値が区間の内部に何個あってもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualMaximumEndpointIntervals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=equal_maximum_endpoint_intervals({3,1,3,2}); assert(v==std::vector<int>({1,1,2,1}));
}
~~~

## 成立する理由

単調減少のスタックに各値と候補左端の数を積む。新値未満の候補は、それより大きい値を挟むため二度と端点になれない。同値の候補と今回の単点が、今の右端の解と一致する。

**関連問題：** [LC3113](https://leetcode.com/problems/find-the-number-of-subarrays-where-boundary-elements-are-maximum/)
