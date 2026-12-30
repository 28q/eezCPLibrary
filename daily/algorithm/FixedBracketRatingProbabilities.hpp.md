---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_49.cpp
    title: tests/sequence_transforms/range2_49.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedBracketRatingProbabilities.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedBracketRatingProbabilities.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FixedBracketRatingProbabilities.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedBracketRatingProbabilities.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedBracketRatingProbabilities.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<std::vector<long double>>\n\
    fixed_bracket_rating_probabilities(const std::vector<int> &rating) {\n  if (rating.empty()\
    \ || !std::has_single_bit(rating.size())) {\n    throw std::invalid_argument(\"\
    power of two bracket required\");\n  }\n  if (rating.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"bracket too long\");\n  }\n  int n =\
    \ int(rating.size());\n  std::vector<std::vector<long double>> rounds(1, std::vector<long\
    \ double>(n, 1));\n  for (int w = 1; w < n; w *= 2) {\n    std::vector<long double>\
    \ next(n);\n    auto &old = rounds.back();\n    for (int l = 0; l < n; l += 2\
    \ * w) {\n      for (int i = l; i < l + w; ++i) {\n        for (int j = l + w;\
    \ j < l + 2 * w; ++j) {\n          long double d = (static_cast<long double>(rating[i])\
    \ - rating[j]) / 400;\n          long double z = std::pow(10.0L, -std::abs(d));\n\
    \          long double large = 1 / (1 + z), small = z / (1 + z), mass = old[i]\
    \ * old[j];\n          next[i] += mass * (d >= 0 ? large : small);\n         \
    \ next[j] += mass * (d >= 0 ? small : large);\n        }\n      }\n    }\n   \
    \ rounds.push_back(std::move(next));\n  }\n  return rounds;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedBracketRatingProbabilities.hpp
  requiredBy:
  - tests/sequence_transforms/range2_49.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedBracketRatingProbabilities.hpp
layout: document
title: "\u56FA\u5B9A\u4E8C\u5206\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306B\u304A\u3051\
  \u308B\u5404\u8981\u7D20\u306E\u52DD\u5229\u6570\u5225\u5230\u9054\u78BA\u7387"
---

強さが整数レーティングの選手が、並び順を固定した二分トーナメントで争う。選手ごとに、各ラウンドを生き残る確率を求める。

## API

`eez::daily::fixed_bracket_rating_probabilities(rating)`

結果 [r][i] は選手 i が r 回勝つ確率。最終行は優勝確率。 人数は正の 2 冪。対戦勝率は $1/(1+10^{(R_j-R_i)/400})$。各対戦の結果は独立。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、結果を含む空間 $O(N\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/FixedBracketRatingProbabilities.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=fixed_bracket_rating_probabilities({1200,1200,1200,1200}); assert(q.back()[0]==0.25L);
}
~~~

## 成立する理由

同一ラウンドで初めて同じ山に入る左右の選手対を各一回だけ計算する。左右がそれぞれ自分の山を勝ち上がる確率の積に直接対戦の勝率を掛け、勝者候補へ足す。

**関連問題：** [TDPC C](https://atcoder.jp/contests/tdpc/tasks/tdpc_tournament)
