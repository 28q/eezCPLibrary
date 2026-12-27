---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_42.cpp
    title: tests/sequence_transforms/range2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistanceBandedPointPairScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistanceBandedPointPairScore.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistanceBandedPointPairScore.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistanceBandedPointPairScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistanceBandedPointPairScore.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct BandedPointPairScore {\n  std::int64_t\
    \ score;\n  int i, j;\n};\ninline std::optional<BandedPointPairScore>\ndistance_banded_point_pair_score(const\
    \ std::vector<std::pair<int, int>> &p, std::int64_t lo,\n                    \
    \             std::int64_t hi) {\n  using I = std::int64_t;\n  if (lo < 0 || hi\
    \ < lo) {\n    throw std::invalid_argument(\"invalid distance band\");\n  }\n\
    \  if (p.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many points\");\n  }\n  for (std::size_t i = 1; i <\
    \ p.size(); ++i) {\n    if (p[i - 1].first > p[i].first) {\n      throw std::invalid_argument(\"\
    points not ordered\");\n    }\n  }\n  std::deque<int> q;\n  int next = 0;\n  std::optional<BandedPointPairScore>\
    \ best;\n  auto key = [&](int j) { return I(p[j].second) - p[j].first; };\n  for\
    \ (int j = 0; j < int(p.size()); ++j) {\n    auto dist = [&](int i) { return I(p[j].first)\
    \ - p[i].first; };\n    while (next < j && dist(next) >= lo) {\n      while (!q.empty()\
    \ && key(q.back()) < key(next)) {\n        q.pop_back();\n      }\n      q.push_back(next++);\n\
    \    }\n    while (!q.empty() && dist(q.front()) > hi) {\n      q.pop_front();\n\
    \    }\n    if (!q.empty()) {\n      int i = q.front();\n      I value = key(i)\
    \ + p[j].first + p[j].second;\n      if (!best || value > best->score ||\n   \
    \       (value == best->score && std::pair{i, j} < std::pair{best->i, best->j}))\
    \ {\n        best = BandedPointPairScore{value, i, j};\n      }\n    }\n  }\n\
    \  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistanceBandedPointPairScore.hpp
  requiredBy:
  - tests/sequence_transforms/range2_42.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistanceBandedPointPairScore.hpp
layout: document
title: "\u8DDD\u96E2\u304C\u6307\u5B9A\u5E2F\u57DF\u306E\u4E8C\u70B9\u304B\u3089\u9AD8\
  \u3055\u548C\u3068\u8DDD\u96E2\u306E\u5408\u8A08\u3092\u6700\u5927\u5316\u3059\u308B"
---

座標順の点 $(x_i,y_i)$ から $i<j$ を選ぶ。点間距離が指定の閉区間内であるという制約のもと、両方の高さと距離の合計を最大化する。

## API

`eez::daily::distance_banded_point_pair_score(points,lo,hi)`

最大値および最適添字対を返す。同点では辞書順最小、不可能なら nullopt。 座標は非減少の int で同座標も可。距離範囲は非負 int64_t、上端以下に下端を置く。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/DistanceBandedPointPairScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=distance_banded_point_pair_score({ {1,3},{2,0},{5,10},{6,-10} },0,1); assert(p && p->score==4 && p->i==0 && p->j==1);
}
~~~

## 成立する理由

右端 $j$ を固定すると、左端の得点への寄与は $y_i-x_i$。許される左端は座標順の窓なので、追加・期限切れを処理しながら単調 deque で最良値を保てる。

**関連問題：** [LC1499](https://leetcode.com/problems/max-value-of-equation/)
