---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_22.cpp
    title: tests/sequence_grid2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_22_samples.cpp
    title: tests/sequence_grid2_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TargetSumRectangleCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetSumRectangleCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TargetSumRectangleCount.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetSumRectangleCount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetSumRectangleCount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_map>\n\
    namespace eez::daily::board {\ninline std::uint64_t target_sum_rectangle_count(const\
    \ Matrix &a, std::int64_t k) {\n  auto [h, w] = detail::shape(a);\n  bool nonneg\
    \ = true;\n  for (auto &row : a) {\n    for (int x : row) {\n      if (x < 0)\
    \ {\n        nonneg = false;\n      }\n    }\n  }\n  if (nonneg && k < 0) {\n\
    \    return 0;\n  }\n  using L = std::int64_t;\n  using U = std::uint64_t;\n \
    \ int A = std::min(h, w), B = std::max(h, w);\n  U ans = 0;\n  for (int t = 0;\
    \ t < A; ++t) {\n    std::vector<L> sum(B);\n    for (int b = t; b < A; ++b) {\n\
    \      for (int j = 0; j < B; ++j) {\n        sum[j] += h <= w ? a[b][j] : a[j][b];\n\
    \      }\n      if (nonneg) {\n        auto le = [&](L x) {\n          U n = 0;\n\
    \          if (x < 0) {\n            return n;\n          }\n          int l =\
    \ 0;\n          L cur = 0;\n          for (int j = 0; j < B; ++j) {\n        \
    \    cur += sum[j];\n            while (cur > x) {\n              cur -= sum[l++];\n\
    \            }\n            n += j + 1 - l;\n          }\n          return n;\n\
    \        };\n        ans += le(k) - le(k - 1);\n      } else {\n        L s =\
    \ 0;\n        std::unordered_map<L, int> cnt{{0, 1}};\n        for (L v : sum)\
    \ {\n          s += v;\n          if (!((k > 0 && s < std::numeric_limits<L>::min()\
    \ + k) ||\n                (k < 0 && s > std::numeric_limits<L>::max() + k)))\
    \ {\n            auto it = cnt.find(s - k);\n            if (it != cnt.end())\
    \ {\n              ans += it->second;\n            }\n          }\n          ++cnt[s];\n\
    \        }\n      }\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TargetSumRectangleCount.hpp
  requiredBy:
  - tests/sequence_grid2_22.cpp
  - tests/sequence_grid2_22_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TargetSumRectangleCount.hpp
layout: document
title: "\u548C\u304C\u6307\u5B9A\u5024\u306B\u306A\u308B\u975E\u7A7A\u9577\u65B9\u5F62\
  \u3092\u6570\u3048\u308B"
---

符号付き整数盤と目標値 K に対し、マスの総和がちょうど K になる非空の軸平行長方形の個数を求める。

## API

`target_sum_rectangle_count(a,k)`。非負盤ではスライド二ポインタ、負値を含む場合は接頭和の頻度表に切り替える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TargetSumRectangleCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(target_sum_rectangle_count({{1,-1},{0,0}},0)==5);
}
~~~
{% endraw %}

## 正当性

二つの行境界を固定すると一次元部分列和になる。非負なら和が K 以下と K−1 以下の二つの窓数の差が答え。負値があれば現在接頭和と K の差が過去に何回現れたかを数える。

## 計算量・制約

$a=\min(H,W), b=\max(H,W)$ として非負盤は時間 $O(a^2 b)$、一般盤は期待 $O(a^2 b)$、空間 $O(b)$。
