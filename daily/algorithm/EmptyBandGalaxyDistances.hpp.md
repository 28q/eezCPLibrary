---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_36.cpp
    title: tests/sequence_grid2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_36_samples.cpp
    title: tests/sequence_grid2_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EmptyBandGalaxyDistances.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EmptyBandGalaxyDistances.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EmptyBandGalaxyDistances.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EmptyBandGalaxyDistances.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EmptyBandGalaxyDistances.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint64_t empty_band_galaxy_distances(const Bits &a, std::uint64_t\
    \ factor) {\n  auto [h, w] = detail::bits(a);\n  if (!factor) {\n    throw std::invalid_argument(\"\
    expansion\");\n  }\n  std::vector<std::uint64_t> rows(h), cols(w);\n  std::uint64_t\
    \ n = 0, ans = 0;\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w;\
    \ ++c) {\n      if (a[r][c] == '1') {\n        ++rows[r];\n        ++cols[c];\n\
    \        ++n;\n      }\n    }\n  }\n  auto axis = [&](const auto &v) {\n    std::uint64_t\
    \ prev = 0;\n    for (auto count : v) {\n      prev += count;\n      auto cross\
    \ = prev * (n - prev), weight = count ? 1 : factor;\n      if (cross && weight\
    \ > (UINT64_MAX - ans) / cross) {\n        throw std::overflow_error(\"distance\
    \ sum\");\n      }\n      ans += weight * cross;\n    }\n  };\n  axis(rows);\n\
    \  axis(cols);\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EmptyBandGalaxyDistances.hpp
  requiredBy:
  - tests/sequence_grid2_36_samples.cpp
  - tests/sequence_grid2_36.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EmptyBandGalaxyDistances.hpp
layout: document
title: "\u7A7A\u306E\u884C\u30FB\u5217\u3092\u62E1\u5E45\u3057\u305F\u5F8C\u306E\u5168\
  \u70B9\u5BFE\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u548C\u3092\u6C42\u3081\
  \u308B"
---

点を置いた0/1盤で、点のない行・列にだけ正整数F倍の幅を与える。拡幅後のすべての異なる点対のマンハッタン距離の総和を、画像を拡張せずに求める。

## API

`empty_band_galaxy_distances(bits,factor)`。F=1は元の盤。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EmptyBandGalaxyDistances.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(empty_band_galaxy_distances({"100","000","001"},3)==8);
}
~~~
{% endraw %}

## 正当性

横・縦を別々に、隣接する2行または2列の境界で距離を足す。左側にL点、右側にR点があれば間の距離はLR対に一度ずつ寄与する。空き帯だけ距離をFに変えれば全寄与を正確に集計できる。

## 計算量・制約

時間 $O(HW)$、補助空間 $O(H+W)$。
