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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnitEditProgression.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitEditProgression.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnitEditProgression.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitEditProgression.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitEditProgression.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct UnitEditProgression {\n  std::int64_t cost;\n\
    \  std::vector<std::int64_t> values;\n};\ninline std::optional<UnitEditProgression>\
    \ unit_edit_progression(const std::vector<int> &a,\n                         \
    \                                       const std::vector<int> &down,\n      \
    \                                                          const std::vector<int>\
    \ &up) {\n  if (a.size() != down.size() || a.size() != up.size()) {\n    throw\
    \ std::invalid_argument(\"price length mismatch\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n    if (down[i] < 0 || up[i] < 0) {\n      throw\
    \ std::invalid_argument(\"negative edit price\");\n    }\n  }\n  if (a.size()\
    \ < 3) {\n    return UnitEditProgression{0, std::vector<std::int64_t>(a.begin(),\
    \ a.end())};\n  }\n  std::optional<UnitEditProgression> best;\n  for (int s =\
    \ -1; s <= 1; ++s) {\n    for (int t = -1; t <= 1; ++t) {\n      std::int64_t\
    \ v = std::int64_t(a[0]) + s, step = std::int64_t(a[1]) + t - v, cost = 0;\n \
    \     std::vector<std::int64_t> out;\n      out.reserve(a.size());\n      for\
    \ (std::size_t i = 0; i < a.size(); ++i, v += step) {\n        const auto d =\
    \ v - a[i];\n        if (d < -1 || d > 1) {\n          break;\n        }\n   \
    \     out.push_back(v);\n        cost += d < 0 ? down[i] : (d > 0 ? up[i] : 0);\n\
    \      }\n      if (out.size() == a.size() && (!best || cost < best->cost)) {\n\
    \        best = UnitEditProgression{cost, std::move(out)};\n      }\n    }\n \
    \ }\n  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitEditProgression.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitEditProgression.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct UnitEditProgression {\n  std::int64_t cost;\n\
    \  std::vector<std::int64_t> values;\n};\ninline std::optional<UnitEditProgression>\
    \ unit_edit_progression(const std::vector<int> &a,\n                         \
    \                                       const std::vector<int> &down,\n      \
    \                                                          const std::vector<int>\
    \ &up) {\n  if (a.size() != down.size() || a.size() != up.size()) {\n    throw\
    \ std::invalid_argument(\"price length mismatch\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n    if (down[i] < 0 || up[i] < 0) {\n      throw\
    \ std::invalid_argument(\"negative edit price\");\n    }\n  }\n  if (a.size()\
    \ < 3) {\n    return UnitEditProgression{0, std::vector<std::int64_t>(a.begin(),\
    \ a.end())};\n  }\n  std::optional<UnitEditProgression> best;\n  for (int s =\
    \ -1; s <= 1; ++s) {\n    for (int t = -1; t <= 1; ++t) {\n      std::int64_t\
    \ v = std::int64_t(a[0]) + s, step = std::int64_t(a[1]) + t - v, cost = 0;\n \
    \     std::vector<std::int64_t> out;\n      out.reserve(a.size());\n      for\
    \ (std::size_t i = 0; i < a.size(); ++i, v += step) {\n        const auto d =\
    \ v - a[i];\n        if (d < -1 || d > 1) {\n          break;\n        }\n   \
    \     out.push_back(v);\n        cost += d < 0 ? down[i] : (d > 0 ? up[i] : 0);\n\
    \      }\n      if (out.size() == a.size() && (!best || cost < best->cost)) {\n\
    \        best = UnitEditProgression{cost, std::move(out)};\n      }\n    }\n \
    \ }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnitEditProgression.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnitEditProgression.hpp
layout: document
title: "\u5404\u70B9\u3092\u4E00\u5EA6\u3060\u30511\u5897\u6E1B\u3057\u3066\u7B49\u5DEE\
  \u5217\u3092\u6700\u5C0F\u8CBB\u7528\u3067\u4F5C\u308B"
---

整数列の各点をそのままにするか、一度だけ1増減する。方向と位置ごとの価格で、等差数列に直す最小費用を求める。

## API

`eez::daily::unit_edit_progression(a,down,up)`

最小費用 `cost` と等差列 `values`。不能なら `nullopt`。 方向別単価は非負。値は編集後に32ビット範囲外でもよい（64ビットで返す）。長さ・価格不正は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/UnitEditProgression.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=unit_edit_progression({1,3,6},{3,3,1},{3,3,3});
    assert(x && x->cost==1 && x->values.back()==5);
}
~~~

## 成立する理由

初めの二項の増減に9通りしかなく、その値を決めれば全項が一意に決まる。残りの各項と元の値との差が0または1以内なら価格を合計し、成立した候補の最小を取る。

**関連問題：** [CF978D](https://codeforces.com/problemset/problem/978/D)
