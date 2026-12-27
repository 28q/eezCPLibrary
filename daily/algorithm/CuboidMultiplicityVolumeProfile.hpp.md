---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/BoxUnionVolume.hpp
    title: "\u8EF8\u5E73\u884C\u306A3\u6B21\u5143\u76F4\u65B9\u4F53\u306E\u548C\u96C6\
      \u5408\u306E\u4F53\u7A4D"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_23.cpp
    title: tests/sequence_grid2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23_samples.cpp
    title: tests/sequence_grid2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CuboidMultiplicityVolumeProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CuboidMultiplicityVolumeProfile.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CuboidMultiplicityVolumeProfile.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CuboidMultiplicityVolumeProfile.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include \"../geometry/BoxUnionVolume.hpp\"\nnamespace eez::daily::board {\ninline\
    \ std::vector<std::uint64_t>\ncuboid_multiplicity_volume_profile(const std::vector<eez::daily::AxisAlignedBox3>\
    \ &boxes) {\n  using I = std::int64_t;\n  using U = std::uint64_t;\n  if (boxes.size()\
    \ > 1000000) {\n    throw std::length_error(\"box count\");\n  }\n  std::vector<U>\
    \ ans(boxes.size() + 1);\n  std::array<std::vector<I>, 3> ax;\n  for (auto b :\
    \ boxes) {\n    std::array<I, 3> l{b.xl, b.yl, b.zl}, r{b.xr, b.yr, b.zr};\n \
    \   for (int d = 0; d < 3; ++d) {\n      if (l[d] > r[d]) {\n        throw std::invalid_argument(\"\
    reversed box\");\n      }\n    }\n    if (b.xl == b.xr || b.yl == b.yr || b.zl\
    \ == b.zr) {\n      continue;\n    }\n    for (int d = 0; d < 3; ++d) {\n    \
    \  ax[d].push_back(l[d]);\n      ax[d].push_back(r[d]);\n    }\n  }\n  if (ax[0].empty())\
    \ {\n    return ans;\n  }\n  std::array<int, 3> size;\n  int V = 1;\n  for (int\
    \ d = 0; d < 3; ++d) {\n    auto &v = ax[d];\n    std::sort(v.begin(), v.end());\n\
    \    v.erase(std::unique(v.begin(), v.end()), v.end());\n    if (v.size() > std::size_t(4000000\
    \ / V)) {\n      throw std::length_error(\"compressed coordinates\");\n    }\n\
    \    size[d] = v.size();\n    V *= size[d];\n  }\n  auto idx = [&](int x, int\
    \ y, int z) { return (x * size[1] + y) * size[2] + z; };\n  std::vector<int> freq(V);\n\
    \  for (auto b : boxes) {\n    if (b.xl == b.xr || b.yl == b.yr || b.zl == b.zr)\
    \ {\n      continue;\n    }\n    std::array<I, 3> l{b.xl, b.yl, b.zl}, r{b.xr,\
    \ b.yr, b.zr};\n    std::array<int, 3> p, q;\n    for (int d = 0; d < 3; ++d)\
    \ {\n      p[d] = std::lower_bound(ax[d].begin(), ax[d].end(), l[d]) - ax[d].begin();\n\
    \      q[d] = std::lower_bound(ax[d].begin(), ax[d].end(), r[d]) - ax[d].begin();\n\
    \    }\n    for (unsigned m = 0; m < 8; ++m) {\n      freq[idx(m & 1 ? q[0] :\
    \ p[0], m & 2 ? q[1] : p[1], m & 4 ? q[2] : p[2])] +=\n          (std::popcount(m)\
    \ % 2 ? -1 : 1);\n    }\n  }\n  for (int axis = 0; axis < 3; ++axis) {\n    for\
    \ (int x = 0; x < size[0]; ++x) {\n      for (int y = 0; y < size[1]; ++y) {\n\
    \        for (int z = 0; z < size[2]; ++z) {\n          if ((axis == 0 && x) ||\
    \ (axis == 1 && y) || (axis == 2 && z)) {\n            freq[idx(x, y, z)] += freq[idx(x\
    \ - (axis == 0), y - (axis == 1), z - (axis == 2))];\n          }\n        }\n\
    \      }\n    }\n  }\n  constexpr U hi = std::numeric_limits<U>::max();\n  for\
    \ (int x = 0; x + 1 < size[0]; ++x) {\n    for (int y = 0; y + 1 < size[1]; ++y)\
    \ {\n      for (int z = 0; z + 1 < size[2]; ++z) {\n        int k = freq[idx(x,\
    \ y, z)];\n        if (!k) {\n          continue;\n        }\n        U v = 1;\n\
    \        std::array<int, 3> at{x, y, z};\n        for (int d = 0; d < 3; ++d)\
    \ {\n          U len = U(ax[d][at[d] + 1]) - U(ax[d][at[d]]);\n          if (v\
    \ > hi / len) {\n            throw std::overflow_error(\"volume\");\n        \
    \  }\n          v *= len;\n        }\n        if (hi - ans[k] < v) {\n       \
    \   throw std::overflow_error(\"volume\");\n        }\n        ans[k] += v;\n\
    \      }\n    }\n  }\n  for (std::size_t i = boxes.size(); i > 1; --i) {\n   \
    \ if (hi - ans[i - 1] < ans[i]) {\n      throw std::overflow_error(\"volume\"\
    );\n    }\n    ans[i - 1] += ans[i];\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/geometry/BoxUnionVolume.hpp
  isVerificationFile: false
  path: daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
  requiredBy:
  - tests/sequence_grid2_23.cpp
  - tests/sequence_grid2_23_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
layout: document
title: "K\u500B\u4EE5\u4E0A\u306E\u76F4\u65B9\u4F53\u3067\u8986\u308F\u308C\u305F\u7A7A\
  \u9593\u306E\u4F53\u7A4D\u3092\u5168K\u3067\u6C42\u3081\u308B"
---

整数座標の直方体を重なりも含めて置く。各正の K について、K 個以上の直方体で覆われた部分の体積を求める。

## API

`cuboid_multiplicity_volume_profile(boxes)`。既存の `eez::daily::AxisAlignedBox3` を使う。圧縮面数の積は400万以下。unionだけなら既存の `box_union_volume`。uint64で表せない体積は overflow_error。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CuboidMultiplicityVolumeProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    using B=eez::daily::AxisAlignedBox3; auto v=cuboid_multiplicity_volume_profile(std::vector<B>{{0,2,0,1,0,1},{1,3,0,1,0,1}}); assert(v[1]==3 && v[2]==1);
}
~~~
{% endraw %}

## 正当性

端点で三軸を座標圧縮すると各小直方体内の被覆数は一定。各入力の八隅に符号付き差分を置き、三軸に累積して被覆数を復元する。各小直方体の正しい体積をその個数のバケットに加え、接尾和を取る。

## 計算量・制約

入力数 $N$、各軸の異なる端点数の積を $V$ として時間 $O(N\log N+V)$、空間 $O(N+V)$。
