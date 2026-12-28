---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_62.cpp
    title: tests/sequence_transforms/range2_62.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctValueSumThresholdWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctValueSumThresholdWindow.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctValueSumThresholdWindow.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctValueSumThresholdWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctValueSumThresholdWindow.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <map>\n#include\
    \ <optional>\n#include <utility>\nnamespace eez::daily {\ninline std::optional<std::pair<int,\
    \ int>>\ndistinct_value_sum_threshold_window(const std::vector<int> &a, std::int64_t\
    \ k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::map<int,\
    \ int> f;\n  std::int64_t s = 0;\n  int l = 0;\n  std::optional<std::pair<int,\
    \ int>> out;\n  for (int r = 0; r < int(a.size()); ++r) {\n    if (a[r] < 0) {\n\
    \      throw std::invalid_argument(\"negative value\");\n    }\n    if (!f[a[r]]++)\
    \ {\n      s += a[r];\n    }\n    while (l <= r && s >= k) {\n      if (!out ||\
    \ r + 1 - l < out->second - out->first) {\n        out = {l, r + 1};\n      }\n\
    \      if (!--f[a[l]]) {\n        s -= a[l];\n      }\n      ++l;\n    }\n  }\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctValueSumThresholdWindow.hpp
  requiredBy:
  - tests/sequence_transforms/range2_62.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctValueSumThresholdWindow.hpp
layout: document
title: "\u7570\u306A\u308B\u5024\u3092\u4E00\u5EA6\u305A\u3064\u8DB3\u3057\u305F\u548C\
  \u304C\u76EE\u6A19\u4EE5\u4E0A\u3068\u306A\u308B\u6700\u77ED\u533A\u9593"
---

非負整数列から、内部の異なる値を一度ずつ足した和が目標以上となる最短の非空区間を求める。

## API

`eez::daily::distinct_value_sum_threshold_window(a,k)`

半開区間の添字対。該当なければ nullopt。目標は符号つき int64_t。

**計算量：** $O(N\log N)$ 時間、$O(D)$ 空間（$D$ は相異値数）。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctValueSumThresholdWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=distinct_value_sum_threshold_window({2,2,3,1},4); assert(p && p->second-p->first==2);
}
~~~

## 成立する理由

窓に初めて現れる値だけを足し、最後に消える値だけを引く。非負性により条件を満たす間だけ左端を詰めればよい。

**関連問題：** [LC3795](https://leetcode.com/problems/minimum-subarray-length-with-distinct-sum-at-least-k/)
