---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_19.cpp
    title: tests/sequence_grid2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_19_samples.cpp
    title: tests/sequence_grid2_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneWageJourney.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneWageJourney.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MonotoneWageJourney.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneWageJourney.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneWageJourney.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t monotone_wage_journey(const Matrix &wage, const Matrix\
    \ &right,\n                                          const Matrix &down) {\n \
    \ auto [h, w] = detail::shape(wage);\n  if (!h || !w || right.size() != std::size_t(h)\
    \ || down.size() != std::size_t(h - 1)) {\n    throw std::invalid_argument(\"\
    shapes\");\n  }\n  std::vector<int> rates;\n  for (auto &r : wage) {\n    for\
    \ (int v : r) {\n      if (v <= 0) {\n        throw std::invalid_argument(\"wage\"\
    );\n      }\n      rates.push_back(v);\n    }\n  }\n  auto ck = [](const Matrix\
    \ &a, int len) {\n    for (auto &r : a) {\n      if (r.size() != static_cast<std::size_t>(len))\
    \ {\n        throw std::invalid_argument(\"edge row\");\n      }\n      for (int\
    \ v : r) {\n        if (v < 0) {\n          throw std::invalid_argument(\"negative\
    \ fee\");\n        }\n      }\n    }\n  };\n  ck(right, w - 1);\n  ck(down, w);\n\
    \  std::sort(rates.begin(), rates.end());\n  rates.erase(std::unique(rates.begin(),\
    \ rates.end()), rates.end());\n  using L = std::int64_t;\n  using P = std::pair<L,\
    \ L>;\n  int R = rates.size();\n  std::vector<std::vector<P>> up(w, std::vector<P>(R,\
    \ {-1, 0}));\n  std::vector<P> left;\n  for (int i = 0; i < h; ++i) {\n    for\
    \ (int j = 0; j < w; ++j) {\n      int rank = std::lower_bound(rates.begin(),\
    \ rates.end(), wage[i][j]) - rates.begin();\n      std::vector<P> here(R, {-1,\
    \ 0});\n      if (!i && !j) {\n        here[rank] = {0, 0};\n      }\n      auto\
    \ advance = [&](const std::vector<P> &from, int cost) {\n        for (int k =\
    \ 0; k < R; ++k) {\n          auto [days, cash] = from[k];\n          if (days\
    \ < 0) {\n            continue;\n          }\n          L extra = std::max<L>(0,\
    \ (L(cost) - cash + rates[k] - 1) / rates[k]);\n          L nd = days + extra\
    \ + 1, nc = cash + extra * rates[k] - cost;\n          auto &dst = here[std::max(rank,\
    \ k)];\n          if (dst.first < 0 || nd < dst.first || (nd == dst.first && nc\
    \ > dst.second)) {\n            dst = {nd, nc};\n          }\n        }\n    \
    \  };\n      if (i) {\n        advance(up[j], down[i - 1][j]);\n      }\n    \
    \  if (j) {\n        advance(left, right[i][j - 1]);\n      }\n      up[j] = here;\n\
    \      left = std::move(here);\n    }\n  }\n  L best = std::numeric_limits<L>::max();\n\
    \  for (auto [d, c] : left) {\n    (void)c;\n    if (d >= 0) {\n      best = std::min(best,\
    \ d);\n    }\n  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotoneWageJourney.hpp
  requiredBy:
  - tests/sequence_grid2_19.cpp
  - tests/sequence_grid2_19_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneWageJourney.hpp
layout: document
title: "\u9802\u70B9\u3067\u306E\u6B8B\u91CF\u5897\u52A0\u30FB\u6709\u6599\u8FBA\u79FB\
  \u52D5\u306B\u3088\u308B\u53F3\u4E0B\u5358\u8ABF\u8DEF\u306E\u6700\u5C11\u624B\u6570"
---

各マスの日給、右・下の辺ごとの通行料が与えられる。所持金0から、その場で1日働くか通行料を払って1日で次のマスに進む。左上から右下に達する最少日数を求める。

## API

`monotone_wage_journey(wage, right, down)`。日給は正、通行料は非負。right は H×(W−1)、down は (H−1)×W。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneWageJourney.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(monotone_wage_journey({{3,1,1}},{{2,5}},{})==5);
}
~~~
{% endraw %}

## 正当性

固定経路で追加の労働が必要なとき、それまでの最高日給の地点で必要分だけ働けばよい。残金は最高日給未満。地点と最高日給が同じなら、日数が少ない状態は必要なら過去の最高日給で1日多く働いて他方の残金を追い越せる。日数が同じ場合だけ残金が多い状態を採用する。

## 計算量・制約

異なる日給の個数を $R$ として時間 $O(HW(R+\log(HW)))$、空間 $O(HW+WR)$。
