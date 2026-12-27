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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicExactSumWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicExactSumWindow.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PeriodicExactSumWindow.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicExactSumWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicExactSumWindow.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PeriodicSumWitness {\n  int start;\n  std::int64_t length;\n};\ninline\
    \ std::optional<PeriodicSumWitness> periodic_exact_sum_window(const std::vector<int>\
    \ &a,\n                                                                   std::int64_t\
    \ target) {\n  using I = std::int64_t;\n  if (a.empty()) {\n    throw std::invalid_argument(\"\
    empty cycle\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"cycle too long\");\n  }\n  I S = 0;\n\
    \  for (int x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"\
    nonpositive cycle entry\");\n    }\n    S += x;\n  }\n  if (target <= 0) {\n \
    \   return std::nullopt;\n  }\n  int n = int(a.size());\n  I blocks = target /\
    \ S, extra = target % S;\n  if (extra == 0) {\n    return PeriodicSumWitness{0,\
    \ blocks * n};\n  }\n  I sum = 0;\n  int r = 0;\n  std::optional<PeriodicSumWitness>\
    \ best;\n  for (int l = 0; l < n; ++l) {\n    while (r < l + n && sum < extra)\
    \ {\n      sum += a[r % n];\n      ++r;\n    }\n    if (sum == extra) {\n    \
    \  I len = blocks * n + (r - l);\n      if (!best || len < best->length) {\n \
    \       best = PeriodicSumWitness{l, len};\n      }\n    }\n    sum -= a[l];\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicExactSumWindow.hpp
  requiredBy:
  - tests/sequence_transforms/range2_39.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicExactSumWindow.hpp
layout: document
title: "\u5468\u671F\u6B63\u6574\u6570\u5217\u304B\u3089\u6307\u5B9A\u548C\u306E\u6700\
  \u77ED\u9023\u7D9A\u533A\u9593\u3092\u6C42\u3081\u308B"
---

正整数列を無限に繰り返した列が与えられる。指定した和になる非空の連続区間のうち、最短のものを求める。

## API

`eez::daily::periodic_exact_sum_window(period,target)`

0 始まりの開始位相と長さを返す。最短が複数なら開始位相が最小、不可能なら nullopt。 周期は非空の正整数列。目標和は int64_t。0 以下の和は達成できない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicExactSumWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=periodic_exact_sum_window({2,1,4},10); assert(q && q->start==0 && q->length==5);
}
~~~

## 成立する理由

長さを完全な周期とそれ未満に分ける。正値のため残り部分の和は周期和未満で、完全周期の個数が割り算で確定する。あとは一周に満たない正の和の窓を尺取りで探す。

**関連問題：** [ABC384D](https://atcoder.jp/contests/abc384/tasks/abc384_d)
