---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/DivideConquerDP.hpp
    title: "\u5206\u5272\u7D71\u6CBB DP \u6700\u9069\u5316\uFF08\u6700\u5DE6\u6700\
      \u5C0F\u4F4D\u7F6E\u304C\u5358\u8ABF\u306A\u884C\u5217\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_30.cpp
    title: tests/sequence_transforms/range2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquareCostSequencePartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareCostSequencePartition.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SquareCostSequencePartition.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareCostSequencePartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SquareCostSequencePartition.hpp.html\n\
    #pragma once\n#include \"../dp/DivideConquerDP.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct SquareCostPartition\
    \ {\n  std::int64_t cost;\n  std::vector<int> ends;\n};\ninline std::optional<SquareCostPartition>\
    \ square_cost_sequence_partition(const std::vector<int> &a,\n                \
    \                                                         int k) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (k < 0) {\n    throw std::invalid_argument(\"\
    negative blocks\");\n  }\n  using I = std::int64_t;\n  int n = int(a.size());\n\
    \  std::vector<I> p(n + 1);\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0)\
    \ {\n      throw std::invalid_argument(\"negative element\");\n    }\n    p[i\
    \ + 1] = p[i] + a[i];\n    if (p[i + 1] > 3037000499LL) {\n      throw std::overflow_error(\"\
    squared sum domain\");\n    }\n  }\n  if (k > n || (n && !k)) {\n    return std::nullopt;\n\
    \  }\n  if (!n) {\n    return SquareCostPartition{0, {}};\n  }\n  constexpr I\
    \ inf = std::numeric_limits<I>::max();\n  std::vector<I> old(n + 1, inf), next(n\
    \ + 1, inf);\n  std::vector<std::vector<int>> cuts(k);\n  old[0] = 0;\n  for (int\
    \ t = 1; t <= k; ++t) {\n    int m = n - t + 1;\n    auto value = [&](int row,\
    \ int col) {\n      int l = t - 1 + col, r = t + row;\n      if (l >= r || old[l]\
    \ == inf) {\n        return inf;\n      }\n      I s = p[r] - p[l];\n      return\
    \ old[l] + s * s;\n    };\n    auto opt = monotone_row_minima(m, m, value);\n\
    \    for (int i = 0; i < m; ++i) {\n      next[t + i] = value(i, opt[i]);\n  \
    \  }\n    cuts[t - 1] = std::move(opt);\n    old.swap(next);\n  }\n  SquareCostPartition\
    \ out{old[n], {}};\n  for (int t = k, r = n; t; --t) {\n    out.ends.push_back(r);\n\
    \    r = t - 1 + cuts[t - 1][r - t];\n  }\n  std::reverse(out.ends.begin(), out.ends.end());\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/dp/DivideConquerDP.hpp
  isVerificationFile: false
  path: daily/algorithm/SquareCostSequencePartition.hpp
  requiredBy:
  - tests/sequence_transforms/range2_30.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquareCostSequencePartition.hpp
layout: document
title: "\u5404\u533A\u9593\u548C\u306E\u4E8C\u4E57\u548C\u3092\u6700\u5C0F\u5316\u3059\
  \u308B\u56FA\u5B9A\u500B\u6570\u306E\u5206\u5272"
---

非負整数列をちょうど $K$ 個の空でない連続区間に分ける。区間ごとの要素和を二乗して足した値の最小値と切断位置を求める。

## API

`eez::daily::square_cost_sequence_partition(a,k)`

最小費用と各区間の排他的な右端。不可能なら nullopt。 非負 int 値。全要素の和は 3037000499 以下とする（費用の64ビット安全域、超過は overflow_error）。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(KN\log N)$ 時間、復元込み $O(KN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SquareCostSequencePartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=square_cost_sequence_partition({1,3,2},2); assert(q && q->cost==20);
}
~~~

## 成立する理由

非負列の累積和は単調であり、二つの区間を交差させた費用差の符号が決まる。そのため各終点の最左の最適切断位置は後戻りしない。区間数ごとの DP の候補を分割統治で狭め、採用位置を逆にたどる。

**関連問題：** [CSES2086](https://cses.fi/problemset/task/2086)
