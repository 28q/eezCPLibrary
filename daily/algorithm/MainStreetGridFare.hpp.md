---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_13.cpp
    title: tests/sequence_grid2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_13_samples.cpp
    title: tests/sequence_grid2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MainStreetGridFare.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MainStreetGridFare.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MainStreetGridFare.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MainStreetGridFare.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MainStreetGridFare.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::int64_t main_street_grid_fare(std::int64_t\
    \ b, std::int64_t k, std::int64_t x,\n                                       \
    \   std::int64_t y, std::int64_t u, std::int64_t v) {\n  if (b < 1 || k < 1 ||\
    \ b > 1000000000 || k > 1000000000) {\n    throw std::invalid_argument(\"period/cost\"\
    );\n  }\n  for (auto p : {x, y, u, v}) {\n    if (p < 0 || p > 1000000000) {\n\
    \      throw std::invalid_argument(\"coordinate\");\n    }\n  }\n  using P = std::pair<std::int64_t,\
    \ std::int64_t>;\n  auto dist = [](P a, P b) { return std::abs(a.first - b.first)\
    \ + std::abs(a.second - b.second); };\n  auto nearest = [&](P p) {\n    auto [x0,\
    \ y0] = p;\n    auto l = x0 / b * b, h = y0 / b * b;\n    return std::array<P,\
    \ 4>{{{l, y0}, {l + b, y0}, {x0, h}, {x0, h + b}}};\n  };\n  auto road = [&](P\
    \ a, P z) -> std::int64_t {\n    auto x1 = a.first, y1 = a.second, x2 = z.first,\
    \ y2 = z.second;\n    auto d = dist(a, z);\n    if (x1 != x2 && x1 % b == 0 &&\
    \ x2 % b == 0 && y1 / b == y2 / b) {\n      return d + 2 * std::min(std::min(y1,\
    \ y2) % b, b - std::max(y1, y2) % b);\n    }\n    if (y1 != y2 && y1 % b == 0\
    \ && y2 % b == 0 && x1 / b == x2 / b) {\n      return d + 2 * std::min(std::min(x1,\
    \ x2) % b, b - std::max(x1, x2) % b);\n    }\n    return d;\n  };\n  P s{x, y},\
    \ t{u, v};\n  std::int64_t ans = k * dist(s, t);\n  for (auto a : nearest(s))\
    \ {\n    for (auto z : nearest(t)) {\n      ans = std::min(ans, k * (dist(s, a)\
    \ + dist(t, z)) + road(a, z));\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MainStreetGridFare.hpp
  requiredBy:
  - tests/sequence_grid2_13_samples.cpp
  - tests/sequence_grid2_13.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MainStreetGridFare.hpp
layout: document
title: "\u4E00\u5B9A\u9593\u9694\u306E\u5927\u901A\u308A\u3060\u3051\u5B89\u3044\u7121\
  \u9650\u683C\u5B50\u306E\u6700\u5C11\u904B\u8CC3"
---

B の倍数の行に沿う水平移動、または B の倍数の列に沿う垂直移動は1、その他の1辺は K の格子を考える。二つの整数座標間の最少料金を求める。

## API

`main_street_grid_fare(b,k,x,y,u,v)`。B,K は1..10^9、座標は0..10^9。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MainStreetGridFare.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(main_street_grid_fare(5,3,1,1,1,3)==6);
}
~~~
{% endraw %}

## 正当性

初めて／最後に使う大通りへの取り付きは、出発／到着セルから上下左右に最も近い大通りへの垂直射影を試せば十分。大通り上での2点間は通常マンハッタン距離だが、同じブロック帯内の平行な別の通りにあるときは、上下あるいは左右の交差点に一度迂回する。大通りを一度も使わない経路も比較する。

## 計算量・制約

時間・領域 $O(1)$。
