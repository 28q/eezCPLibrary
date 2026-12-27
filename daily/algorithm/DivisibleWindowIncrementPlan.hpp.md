---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_39.cpp
    title: tests/sequence_transforms/range2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleWindowIncrementPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleWindowIncrementPlan.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DivisibleWindowIncrementPlan.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleWindowIncrementPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleWindowIncrementPlan.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct DivisibleWindowIncrements {\n  std::int64_t moves;\n  std::vector<int>\
    \ residues;\n};\ninline DivisibleWindowIncrements divisible_window_increment_plan(const\
    \ std::vector<int> &a, int L,\n                                              \
    \                   int m) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"array too long\");\n  }\n  if (L <= 0\
    \ || L > int(a.size()) || m <= 0) {\n    throw std::invalid_argument(\"invalid\
    \ width or modulus\");\n  }\n  const I inf = std::numeric_limits<I>::max();\n\
    \  std::vector<I> v(m, inf);\n  v[0] = 0;\n  std::vector<std::vector<int>> take(L,\
    \ std::vector<int>(m));\n  for (int g = 0; g < L; ++g) {\n    std::vector<I> cost(m),\
    \ w(m, inf);\n    for (std::size_t i = g; i < a.size(); i += L) {\n      int z\
    \ = int((I(a[i]) % m + m) % m);\n      for (int t = 0; t < m; ++t) {\n       \
    \ cost[t] += (I(t) - z + m) % m;\n      }\n    }\n    for (int r = 0; r < m; ++r)\
    \ {\n      if (v[r] != inf) {\n        for (int t = 0; t < m; ++t) {\n       \
    \   int s = int((I(r) + t) % m);\n          if (v[r] + cost[t] < w[s]) {\n   \
    \         w[s] = v[r] + cost[t];\n            take[g][s] = t;\n          }\n \
    \       }\n      }\n    }\n    v.swap(w);\n  }\n  std::vector<int> res(L);\n \
    \ int s = 0;\n  for (int g = L - 1; g >= 0; --g) {\n    int t = take[g][s];\n\
    \    res[g] = t;\n    s = int((I(s) - t + m) % m);\n  }\n  return {v[0], res};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DivisibleWindowIncrementPlan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_39.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DivisibleWindowIncrementPlan.hpp
layout: document
title: "\u5168\u56FA\u5B9A\u9577\u7A93\u306E\u548C\u3092\u6CD5\u306E\u500D\u6570\u306B\
  \u3059\u308B\u6700\u5C11\u52A0\u7B97\u3092\u6C42\u3081\u308B"
---

整数列の任意の要素を 1 ずつ増やす。長さ $L$ の全連続区間の和が $M$ の倍数となる最少加算回数を求める。

## API

`eez::daily::divisible_window_increment_plan(values,l,m)`

最少回数と、添字を $L$ で割った各余りに対応する完成値の剰余を返す。 $1\le L\le N$、$M>0$。入力は負でもよく、加算のみ。全要素を同値にする問題ではない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NM+LM^2)$ 時間、$O(LM)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DivisibleWindowIncrementPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=divisible_window_increment_plan({1,2,1},2,3); assert(q.moves==0);
}
~~~

## 成立する理由

隣り合う窓和の差から、添字が $L$ 離れた値の剰余は一致する必要がある。各添字類で最終剰余ごとの加算数を求め、その代表剰余の和が 0 になるように DP する。この二条件は十分でもある。

**関連問題：** [ABC419E](https://atcoder.jp/contests/abc419/tasks/abc419_e)
