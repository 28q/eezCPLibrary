---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_41.cpp
    title: tests/sequence_transforms/range2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KnockoutPrizeAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnockoutPrizeAllocation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/KnockoutPrizeAllocation.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnockoutPrizeAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/KnockoutPrizeAllocation.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct KnockoutPrizeProfile {\n  std::int64_t best;\n  std::vector<std::int64_t>\
    \ champion;\n};\ninline KnockoutPrizeProfile knockout_prize_allocation(const std::vector<std::vector<int>>\
    \ &c) {\n  using I = std::int64_t;\n  if (c.empty() || !std::has_single_bit(c.size()))\
    \ {\n    throw std::invalid_argument(\"need a power of two players\");\n  }\n\
    \  if (c.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"bracket too large\");\n  }\n  int n = int(c.size()), R =\
    \ int(std::countr_zero(c.size()));\n  for (const auto &w : c) {\n    if (int(w.size())\
    \ != R + 1) {\n      throw std::invalid_argument(\"bad prize row\");\n    }\n\
    \  }\n  std::vector<I> v(n);\n  for (int h = 0; h < R; ++h) {\n    int d = 1 <<\
    \ h;\n    for (int l = 0; l < n; l += 2 * d) {\n      I left = std::numeric_limits<I>::min(),\
    \ right = left;\n      for (int i = l; i < l + d; ++i) {\n        left = std::max(left,\
    \ v[i] + c[i][h]);\n      }\n      for (int i = l + d; i < l + 2 * d; ++i) {\n\
    \        right = std::max(right, v[i] + c[i][h]);\n      }\n      for (int i =\
    \ l; i < l + d; ++i) {\n        v[i] += right;\n      }\n      for (int i = l\
    \ + d; i < l + 2 * d; ++i) {\n        v[i] += left;\n      }\n    }\n  }\n  for\
    \ (int i = 0; i < n; ++i) {\n    v[i] += c[i][R];\n  }\n  return {*std::max_element(v.begin(),\
    \ v.end()), v};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KnockoutPrizeAllocation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_41.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KnockoutPrizeAllocation.hpp
layout: document
title: "\u5B8C\u5168\u4E8C\u5206\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306E\u9078\u624B\
  \u30FB\u52DD\u5229\u6570\u5225\u91CD\u307F\u306E\u6700\u5927\u7DCF\u548C"
---

葉の順序が固定された完全二分トーナメントで、各節点は左右の子の選択の一方を選ぶ。葉ごとの勝利回数別の重みが与えられるとき、全葉の重み和を最大化する。

## API

`eez::daily::knockout_prize_allocation(prizes)`

各選手を優勝させた場合の最適総額と、全体最適を返す。 選手は $P=2^R$ 人。各行は勝利数 $0,\ldots,R$ の符号付き int 賞金。1 人大会も可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(P\log P)$ 時間、$O(P)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/KnockoutPrizeAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=knockout_prize_allocation({ {0,3},{0,7} }); assert(q.best==7 && q.champion[0]==3);
}
~~~

## 成立する理由

各部分表で、指定選手を勝者としてまだその選手の賞金を計上しない値を持つ。二部分表を結合する際、負ける側の勝者にはその時点の勝利数の賞金を決めて最適値を一つ取ればよい。

**関連問題：** [ABC263F](https://atcoder.jp/contests/abc263/tasks/abc263_f)
