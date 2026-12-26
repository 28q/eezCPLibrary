---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_10.cpp
    title: tests/sequence_grid2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_10_samples.cpp
    title: tests/sequence_grid2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LampFacingCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LampFacingCoverage.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LampFacingCoverage.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LampFacingCoverage.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LampFacingCoverage.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct LampCoverage {\n  int unlit;\n  std::vector<int> rotations;\n};\n\
    inline LampCoverage lamp_facing_coverage(const Matrix &a) {\n  auto [h, w] = detail::shape(a);\n\
    \  if (h > 8 || w > 8) {\n    throw std::invalid_argument(\"board exceeds 8x8\"\
    );\n  }\n  constexpr int dirs[] = {0, 1, 5, 3, 7, 15}, choices[] = {0, 4, 2, 4,\
    \ 4, 1};\n  std::vector<std::vector<std::uint64_t>> rays;\n  int empty = 0;\n\
    \  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      int\
    \ x = a[r][c];\n      if (x < 0 || x > 6) {\n        throw std::invalid_argument(\"\
    floor\");\n      }\n      if (!x) {\n        ++empty;\n      } else if (x != 6)\
    \ {\n        if (rays.size() == 8) {\n          throw std::invalid_argument(\"\
    too many lamps\");\n        }\n        std::vector<std::uint64_t> options;\n \
    \       for (int rot = 0; rot < choices[x]; ++rot) {\n          std::uint64_t\
    \ lit = 0;\n          for (int t = 0; t < 4; ++t) {\n            if (!(dirs[x]\
    \ >> t & 1)) {\n              continue;\n            }\n            int d = (t\
    \ + rot) % 4, i = r + detail::dr[d], j = c + detail::dc[d];\n            while\
    \ (i >= 0 && i < h && j >= 0 && j < w && a[i][j] != 6) {\n              if (!a[i][j])\
    \ {\n                lit |= std::uint64_t(1) << (i * w + j);\n              }\n\
    \              i += detail::dr[d];\n              j += detail::dc[d];\n      \
    \      }\n          }\n          options.push_back(lit);\n        }\n        rays.push_back(options);\n\
    \      }\n    }\n  }\n  LampCoverage best{empty + 1, {}};\n  std::vector<int>\
    \ path(rays.size());\n  auto search = [&](auto &&self, std::size_t at, std::uint64_t\
    \ lit) -> void {\n    if (at == rays.size()) {\n      int lack = empty - std::popcount(lit);\n\
    \      if (lack < best.unlit) {\n        best = {lack, path};\n      }\n     \
    \ return;\n    }\n    for (int r = 0; r < static_cast<int>(rays[at].size()); ++r)\
    \ {\n      path[at] = r;\n      self(self, at + 1, lit | rays[at][r]);\n    }\n\
    \  };\n  search(search, 0, 0);\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LampFacingCoverage.hpp
  requiredBy:
  - tests/sequence_grid2_10_samples.cpp
  - tests/sequence_grid2_10.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LampFacingCoverage.hpp
layout: document
title: "\u6700\u59278\u706F\u306E\u76F4\u7DDA\u7167\u660E\u306E\u5411\u304D\u3092\u9078\
  \u3073\u6697\u3044\u30BB\u30EB\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

8×8以下の壁付き盤に、単方向・対向・直角・三方向・四方向の直線ランプを最大8個置く。各ランプを90度単位で回転し、どの光も当たらない空きセルを最小にする。

## API

`lamp_facing_coverage(a)`。0=空き、1..5=上述の型、6=壁。向き0は順に上・上下・上右・上右下・全方向。ランプ同士は光を遮らない。回転は時計回り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LampFacingCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=lamp_facing_coverage({{0,1,0}});
    assert(a.unlit==1 && a.rotations.size()==1);
}
~~~
{% endraw %}

## 正当性

各灯の各向きについて、壁で止まる光線上の空きセルを64bitの集合にする。全ての向きの組について集合和の大きさを取り、最大のものを保持すれば最適。

## 計算量・制約

$C\le8$ 灯、$H,W\le8$ とし、時間 $O(HW+C(H+W)+4^C)$、領域 $O(C+HW)$。
