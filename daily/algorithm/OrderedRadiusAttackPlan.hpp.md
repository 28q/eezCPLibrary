---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_03.cpp
    title: tests/sequence_transforms/range2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedRadiusAttackPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedRadiusAttackPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedRadiusAttackPlan.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedRadiusAttackPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedRadiusAttackPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RadiusAttackPlan {\n  std::int64_t attacks;\n  std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> batches;\n};\n// Each hit centered at x damages every target\
    \ in [x-radius,x+radius].\ninline RadiusAttackPlan ordered_radius_attack_plan(std::vector<std::pair<int,\
    \ int>> points,\n                                                   int radius,\
    \ int damage) {\n  if (radius < 0 || damage <= 0) {\n    throw std::invalid_argument(\"\
    invalid attack parameters\");\n  }\n  if (points.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many targets\");\n  }\n  std::sort(points.begin(),\
    \ points.end());\n  RadiusAttackPlan ans{0, {}};\n  std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> active;\n  std::size_t first = 0;\n  std::int64_t units = 0;\n\
    \  for (auto [x, hp] : points) {\n    if (hp < 0) {\n      throw std::invalid_argument(\"\
    negative health\");\n    }\n    while (first < active.size() && active[first].first\
    \ < x) {\n      units -= active[first].second;\n      ++first;\n    }\n    auto\
    \ need = (std::int64_t(hp) + damage - 1) / damage;\n    if (need > units) {\n\
    \      auto more = need - units;\n      const auto center = std::int64_t(x) +\
    \ radius;\n      ans.attacks += more;\n      ans.batches.emplace_back(center,\
    \ more);\n      active.emplace_back(center + radius, more);\n      units = need;\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedRadiusAttackPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedRadiusAttackPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RadiusAttackPlan {\n  std::int64_t attacks;\n  std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> batches;\n};\n// Each hit centered at x damages every target\
    \ in [x-radius,x+radius].\ninline RadiusAttackPlan ordered_radius_attack_plan(std::vector<std::pair<int,\
    \ int>> points,\n                                                   int radius,\
    \ int damage) {\n  if (radius < 0 || damage <= 0) {\n    throw std::invalid_argument(\"\
    invalid attack parameters\");\n  }\n  if (points.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many targets\");\n  }\n  std::sort(points.begin(),\
    \ points.end());\n  RadiusAttackPlan ans{0, {}};\n  std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> active;\n  std::size_t first = 0;\n  std::int64_t units = 0;\n\
    \  for (auto [x, hp] : points) {\n    if (hp < 0) {\n      throw std::invalid_argument(\"\
    negative health\");\n    }\n    while (first < active.size() && active[first].first\
    \ < x) {\n      units -= active[first].second;\n      ++first;\n    }\n    auto\
    \ need = (std::int64_t(hp) + damage - 1) / damage;\n    if (need > units) {\n\
    \      auto more = need - units;\n      const auto center = std::int64_t(x) +\
    \ radius;\n      ans.attacks += more;\n      ans.batches.emplace_back(center,\
    \ more);\n      active.emplace_back(center + radius, more);\n      units = need;\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedRadiusAttackPlan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedRadiusAttackPlan.hpp
layout: document
title: "\u4E00\u6B21\u5143\u306E\u7BC4\u56F2\u30C0\u30E1\u30FC\u30B8\u3067\u5168\u3066\
  \u306E\u6575\u3092\u5012\u3059"
---

数直線上の各点に体力がある。任意の中心から距離 $R$ 以下の全点に同じダメージを与えて全体を倒す最少回数を求める。

## API

`eez::daily::ordered_radius_attack_plan(points,radius,damage)`

最少回数 `attacks` と中心ごとの圧縮攻撃列 `batches`。 各点は `{座標,体力}`。座標の重複可。体力・半径は非負、ダメージは正。違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedRadiusAttackPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=ordered_radius_attack_plan({ {1,3},{3,5},{8,1} },1,2);
    assert(x.attacks==4);
}
~~~

## 成立する理由

最左の生存点 $x$ を倒すのに不足する回数の攻撃は不可欠。その点に届く攻撃を $x+R$ まで右に動かしても右側の効力は減らず、左側には生存点がない。有効範囲の右端の昇順に期限を管理して左から繰り返す。

**関連問題：** [ABC153 F](https://atcoder.jp/contests/abc153/tasks/abc153_f)
