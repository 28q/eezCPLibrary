---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_15.cpp
    title: tests/sequence_grid2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_15_samples.cpp
    title: tests/sequence_grid2_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingSandStencil.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingSandStencil.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RotatingSandStencil.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingSandStencil.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingSandStencil.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct StencilSand {\n  std::vector<std::vector<std::int64_t>> sand;\n  std::int64_t\
    \ lost = 0;\n};\ninline StencilSand rotating_sand_stencil(const Matrix &a) {\n\
    \  auto [n, w] = detail::shape(a);\n  if (n < 1 || n != w || !(n & 1)) {\n   \
    \ throw std::invalid_argument(\"odd square\");\n  }\n  StencilSand out;\n  for\
    \ (const auto &row : a) {\n    for (int v : row) {\n      if (v < 0) {\n     \
    \   throw std::invalid_argument(\"negative sand\");\n      }\n    }\n    out.sand.emplace_back(row.begin(),\
    \ row.end());\n  }\n  int r = n / 2, c = n / 2, left = n * n - 1;\n  for (int\
    \ steps = 1, d = 3; left; ++steps) {\n    for (int z = 0; z < 2 && left; ++z)\
    \ {\n      for (int k = 0; k < steps && left; ++k) {\n        --left;\n      \
    \  int y = detail::dr[d], x = detail::dc[d];\n        r += y;\n        c += x;\n\
    \        auto v = out.sand[r][c];\n        out.sand[r][c] = 0;\n        auto remain\
    \ = v;\n        auto put = [&](int f, int s, std::int64_t qty) {\n          int\
    \ a = r + f * y + s * x, b = c + f * x - s * y;\n          if (a < 0 || a >= n\
    \ || b < 0 || b >= n) {\n            out.lost += qty;\n          } else {\n  \
    \          out.sand[a][b] += qty;\n          }\n        };\n        auto portion\
    \ = [&](int f, int s, int pct) {\n          auto qty = (v / 100) * pct + (v %\
    \ 100) * pct / 100;\n          remain -= qty;\n          put(f, s, qty);\n   \
    \     };\n        for (int side : {-1, 1}) {\n          portion(-1, side, 1);\n\
    \          portion(0, side, 7);\n          portion(0, 2 * side, 2);\n        \
    \  portion(1, side, 10);\n        }\n        portion(2, 0, 5);\n        put(1,\
    \ 0, remain);\n      }\n      d = (d + 3) % 4;\n    }\n  }\n  return out;\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RotatingSandStencil.hpp
  requiredBy:
  - tests/sequence_grid2_15.cpp
  - tests/sequence_grid2_15_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RotatingSandStencil.hpp
layout: document
title: "\u6E26\u5DFB\u304D\u306B\u9032\u3080\u7802\u306E\u5206\u914D\u30D1\u30BF\u30FC\
  \u30F3\u3092\u56DE\u8EE2\u3057\u76E4\u5916\u6D41\u51FA\u3092\u6C42\u3081\u308B"
---

奇数辺の砂量盤の中心から左・下・右・上と渦巻きに歩く。踏み入れたセルの砂を、進行方向に回転した固定の割合配置に分配し、端から出た砂量を求める。

## API

`rotating_sand_stencil(a)`。前方を f、直交方向を s とし −f±s は1%ずつ、±s は7%ずつ、±2s は2%ずつ、f±s は10%ずつ、2f は5%。各量を個別切捨て、残りは f へ。初期の中心は踏まず、その上の砂も保持する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotatingSandStencil.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=rotating_sand_stencil({{0,0,0},{100,0,0},{0,0,0}});
    assert(z.lost>0 && z.lost<=100);
}
~~~
{% endraw %}

## 正当性

各ステップで出発量を確定し、整数比の各行き先を同じ基底で回転する。残余を別に運ぶため、各回で盤内・盤外を合わせた砂の総量は厳密に保存される。中心からの歩長を1,1,2,2,…と増やせば全ての対象セルを一度ずつ処理できる。

## 計算量・制約

時間・領域 $O(N^2)$。
