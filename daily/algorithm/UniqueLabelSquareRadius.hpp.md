---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_41.cpp
    title: tests/sequence_grid2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_41_samples.cpp
    title: tests/sequence_grid2_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueLabelSquareRadius.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueLabelSquareRadius.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UniqueLabelSquareRadius.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueLabelSquareRadius.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueLabelSquareRadius.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct UniqueSquareLabels {\n  bool possible;\n  std::vector<int> ids;\n\
    \  std::optional<std::int64_t> first_bad;\n};\ninline UniqueSquareLabels unique_label_square_radius(const\
    \ std::vector<Cell> &p,\n                                                    \
    \ const std::vector<int> &labels) {\n  if (p.size() != labels.size()) {\n    throw\
    \ std::invalid_argument(\"labels\");\n  }\n  if (p.size() > std::size_t(std::numeric_limits<int>::max()))\
    \ {\n    throw std::length_error(\"size\");\n  }\n  using I = std::int64_t;\n\
    \  constexpr I inf = std::numeric_limits<I>::max();\n  std::map<int, I> nearest;\n\
    \  I bad = inf;\n  auto d = [](Cell q) {\n    return std::max(std::abs(std::int64_t(q.r)),\
    \ std::abs(std::int64_t(q.c)));\n  };\n  for (std::size_t i = 0; i < p.size();\
    \ ++i) {\n    I v = d(p[i]);\n    auto [it, fresh] = nearest.emplace(labels[i],\
    \ v);\n    if (!fresh) {\n      bad = std::min(bad, std::max(it->second, v));\n\
    \      it->second = std::min(it->second, v);\n    }\n  }\n  UniqueSquareLabels\
    \ z{bad != 0, {}, std::nullopt};\n  if (bad != inf) {\n    z.first_bad = bad;\n\
    \  }\n  for (int i = 0; i < int(p.size()); ++i) {\n    if (d(p[i]) < bad) {\n\
    \      z.ids.push_back(i);\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniqueLabelSquareRadius.hpp
  requiredBy:
  - tests/sequence_grid2_41.cpp
  - tests/sequence_grid2_41_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniqueLabelSquareRadius.hpp
layout: document
title: "\u30E9\u30D9\u30EB\u91CD\u8907\u3092\u8D77\u3053\u3055\u306A\u3044\u539F\u70B9\
  \u4E2D\u5FC3\u306E\u6B63\u65B9\u5F62\u306B\u5165\u308B\u70B9\u3092\u6700\u5927\u5316\
  \u3059\u308B"
---

座標とラベルを持つ点列を与える。原点中心で軸平行な閉正方形に、同じラベルの点が二つ入らないよう半辺長を決める。同時に入る境界点を分離せず、最大個数を求める。

## API

`unique_label_square_radius(points,labels)`。ラベルは整数。半辺0も許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UniqueLabelSquareRadius.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=unique_label_square_radius({{0,1},{2,0},{0,2}},{3,4,4}); assert(z.ids.size()==1 && z.first_bad==2);
}
~~~
{% endraw %}

## 正当性

ラベルごとの二番目に小さいチェビシェフ距離が、そのラベルの重複が初めて起こる半径。これらの最小値より小さい距離をすべて採用すれば最大となる。

## 計算量・制約

$N$ 点、異なるラベル数 $D$ として時間 $O(N\log(D+1))$、空間 $O(N)$。
