---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_31.cpp
    title: tests/sequence_transforms/range2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumMinusPeak.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumMinusPeak.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubarraySumMinusPeak.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumMinusPeak.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumMinusPeak.hpp.html\n\
    #pragma once\n#include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct SumMinusPeakResult {\n  std::int64_t score;\n  int l, r;\n};\ninline\
    \ std::optional<SumMinusPeakResult> subarray_sum_minus_peak(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    return std::nullopt;\n  }\n  using I = std::int64_t;\n  using P = std::pair<I,\
    \ int>;\n  struct Bounds {\n    P low, high;\n  };\n  auto merge = [](Bounds a,\
    \ Bounds b) {\n    return Bounds{std::min(a.low, b.low), std::max(a.high, b.high)};\n\
    \  };\n  std::vector<Bounds> v;\n  I sum = 0;\n  v.push_back({{0, 0}, {0, 0}});\n\
    \  int n = int(a.size());\n  for (int i = 0; i < n; ++i) {\n    sum += a[i];\n\
    \    v.push_back({{sum, i + 1}, {sum, i + 1}});\n  }\n  SegmentTree<Bounds, decltype(merge)>\
    \ tree(\n      std::move(v), {{std::numeric_limits<I>::max(), 0}, {std::numeric_limits<I>::min(),\
    \ 0}},\n      merge);\n  std::vector<int> st;\n  SumMinusPeakResult best{0, 0,\
    \ 1};\n  for (int i = 0; i <= n; ++i) {\n    while (!st.empty() && (i == n ||\
    \ a[st.back()] <= a[i])) {\n      int k = st.back();\n      st.pop_back();\n \
    \     int L = st.empty() ? 0 : st.back() + 1;\n      auto left = tree.fold(L,\
    \ k + 1).low, right = tree.fold(k + 1, i + 1).high;\n      I score = right.first\
    \ - left.first - a[k];\n      if (score > best.score) {\n        best = {score,\
    \ left.second, right.second};\n      }\n    }\n    if (i < n) {\n      st.push_back(i);\n\
    \    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SubarraySumMinusPeak.hpp
  requiredBy:
  - tests/sequence_transforms/range2_31.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarraySumMinusPeak.hpp
layout: document
title: "\u533A\u9593\u548C\u304B\u3089\u6700\u5927\u8981\u7D20\u4E00\u500B\u3092\u9664\
  \u3044\u305F\u5024\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列から非空連続区間を選び、その総和から最大要素を一度引く。得点最大の区間を求める。

## API

`eez::daily::subarray_sum_minus_peak(a)`

最大得点と半開区間。空列なら nullopt。 値は任意の int。最大が複数あっても一個だけ除く。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarraySumMinusPeak.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subarray_sum_minus_peak({-3,2,9,-1,4}); assert(q && q->score==5);
}
~~~

## 成立する理由

最も右の最大要素を代表とし、各代表が有効な左端・右端範囲を単調スタックで求める。区間和の最大化には、左境界の累積和が最小・右境界の累積和が最大になる組を独立に選べばよい。

**関連問題：** [CF1359D](https://codeforces.com/contest/1359/problem/D)
