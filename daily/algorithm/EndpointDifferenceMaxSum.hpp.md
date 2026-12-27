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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EndpointDifferenceMaxSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndpointDifferenceMaxSum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EndpointDifferenceMaxSum.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndpointDifferenceMaxSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EndpointDifferenceMaxSum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct EndpointDifferenceSum\
    \ {\n  std::int64_t sum;\n  int l, r;\n};\ninline std::optional<EndpointDifferenceSum>\
    \ endpoint_difference_max_sum(const std::vector<int> &a,\n                   \
    \                                                     std::int64_t k) {\n  using\
    \ I = std::int64_t;\n  if (k < 0 || k > 4294967295LL) {\n    throw std::invalid_argument(\"\
    invalid gap\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::map<I,\
    \ std::pair<I, int>> pre;\n  std::optional<EndpointDifferenceSum> best;\n  I p\
    \ = 0;\n  for (int i = 0; i < int(a.size()); ++i) {\n    I x = a[i], end = p +\
    \ x;\n    for (I z : {x - k, x + k}) {\n      auto it = pre.find(z);\n      if\
    \ (it != pre.end()) {\n        I val = end - it->second.first;\n        int l\
    \ = it->second.second;\n        if (!best || val > best->sum ||\n            (val\
    \ == best->sum && std::pair{l, i + 1} < std::pair{best->l, best->r})) {\n    \
    \      best = EndpointDifferenceSum{val, l, i + 1};\n        }\n      }\n    }\n\
    \    auto [it, fresh] = pre.emplace(x, std::pair{p, i});\n    if (!fresh) {\n\
    \      it->second = std::min(it->second, std::pair{p, i});\n    }\n    p = end;\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EndpointDifferenceMaxSum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_44.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EndpointDifferenceMaxSum.hpp
layout: document
title: "\u4E21\u7AEF\u306E\u5024\u306E\u5DEE\u304C\u6307\u5B9A\u5024\u3068\u306A\u308B\
  \u533A\u9593\u306E\u6700\u5927\u548C\u3092\u6C42\u3081\u308B"
---

整数列に対して、両端の値の絶対差が $K$ となる長さ 2 以上の区間を選ぶ。区間和の最大値と区間を求める。

## API

`eez::daily::endpoint_difference_max_sum(values,k)`

0 始まり半開区間と符号付き最大和。該当なしは nullopt とし、最大和が負の場合と区別する。 $0\le K\le2^{32}-1$。同点は区間の辞書順、$K=0$ でも異なる二つの添字が必要。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EndpointDifferenceMaxSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=endpoint_difference_max_sum({-1,-2,-3,-4},2); assert(q && q->sum==-6);
}
~~~

## 成立する理由

右端値が $v$ のとき左端値は $v-K$ または $v+K$。各値ごとに左端直前の最小累積和を保てば候補区間和の最大を得る。

**関連問題：** [LC3026](https://leetcode.com/problems/maximum-good-subarray-sum/)
