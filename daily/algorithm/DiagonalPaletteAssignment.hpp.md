---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/optimization/RectangularAssignment.hpp
    title: "\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u8CBB\u7528\u5272\u5F53"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_05.cpp
    title: tests/sequence_grid_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiagonalPaletteAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiagonalPaletteAssignment.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiagonalPaletteAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiagonalPaletteAssignment.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../optimization/RectangularAssignment.hpp\"\
    \nnamespace eez::daily::board {\nstruct DiagonalPalettePlan {\n    std::int64_t\
    \ cost;\n    std::vector<int> palette;\n};\n// Color class (r+c) mod k uniformly;\
    \ all k class colors distinct. Nonnegative recolor cost table.\ninline std::optional<DiagonalPalettePlan>\
    \ diagonal_palette_assignment(const Matrix &p, int k,\n                      \
    \                                                const Matrix &price) {\n    if\
    \ (k <= 0)\n        throw std::invalid_argument(\"positive class count required\"\
    );\n    auto [h, w] = detail::shape(p);\n    auto [c, d] = detail::shape(price);\n\
    \    if (c != d)\n        throw std::invalid_argument(\"price table not square\"\
    );\n    for (auto const &row : price)\n        for (auto x : row)\n          \
    \  if (x < 0)\n                throw std::invalid_argument(\"negative paint cost\"\
    );\n    for (auto const &row : p)\n        for (auto x : row)\n            if\
    \ (x < 0 || x >= c)\n                throw std::invalid_argument(\"input color\
    \ out of palette\");\n    if (k > c)\n        return {};\n    std::vector<std::vector<std::int64_t>>\
    \ cost(k, std::vector<std::int64_t>(c));\n    for (int i = 0; i < h; ++i)\n  \
    \      for (int j = 0; j < w; ++j) {\n            int s = static_cast<int>((std::int64_t(i)\
    \ + j) % k);\n            for (int x = 0; x < c; ++x)\n                cost[s][x]\
    \ += price[p[i][j]][x];\n        }\n    std::int64_t base = 0;\n    for (auto\
    \ &row : cost) {\n        auto least = *std::min_element(row.begin(), row.end());\n\
    \        base += least;\n        for (auto &x : row)\n            x -= least;\n\
    \    }\n    auto r = eez::daily::rectangular_assignment(cost);\n    DiagonalPalettePlan\
    \ plan{base + r.cost, {}};\n    for (auto x : r.column)\n        plan.palette.push_back(static_cast<int>(x));\n\
    \    return plan;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/optimization/RectangularAssignment.hpp
  isVerificationFile: false
  path: daily/algorithm/DiagonalPaletteAssignment.hpp
  requiredBy:
  - tests/sequence_grid_05.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiagonalPaletteAssignment.hpp
layout: document
title: "(i+j) mod K \u3054\u3068\u306B\u7570\u306A\u308B\u30E9\u30D9\u30EB\u3092\u5272\
  \u308A\u5F53\u3066\u308B\u6700\u5C0F\u5909\u66F4\u8CBB\u7528"
---

整数色の盤面、色変換費用、正整数 $K$ に対し、$(i+j)\bmod K$ の等しいセルを同色にし、異なる剰余類には別色を割り当てる最小費用を求める。

## API

`diagonal_palette_assignment(p,k,price)`（名前空間 `eez::daily::board`）

`price[a][b]` は非負 32 bit 費用。元の色は `0..C-1`。空の剰余類にも相異なる色を割り当てるので $K>C$ は `nullopt`。`DiagonalPalettePlan{cost,palette}` が最適値と類ごとの色。対角費用も入力値を使用。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiagonalPaletteAssignment.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=diagonal_palette_assignment({{0,1},{1,0}},2,{{0,5},{5,0}});
    assert(p && p->cost==0);
}
~~~
{% endraw %}

## 判定の根拠

各剰余類で、一つの新色を選んだときの全セルの変換費用を合算する。異なる色を選ぶ条件は類と新色の二部割当である。各行から最小値を引いてから長方形割当を解き、引いた定数を戻す。

## 計算量と契約

時間 $O(HWC+K^2 C+C^2)$、追加空間 $O(KC)$。既存の長方形割当の 64 bit 安全域を超える費用差は `overflow_error`。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
