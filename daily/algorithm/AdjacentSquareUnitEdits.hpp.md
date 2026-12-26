---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_07.cpp
    title: tests/sequence_grid2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSquareUnitEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSquareUnitEdits.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdjacentSquareUnitEdits.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSquareUnitEdits.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSquareUnitEdits.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct AdjacentSquareEdits {\n  std::uint64_t steps;\n  std::vector<std::vector<std::int64_t>>\
    \ coeff;\n};\ninline std::optional<AdjacentSquareEdits> adjacent_square_unit_edits(const\
    \ Matrix &a,\n                                                               \
    \      const Matrix &b) {\n  auto shape = detail::shape(a);\n  auto [h, w] = shape;\n\
    \  if (shape != detail::shape(b) || !h || !w) {\n    throw std::invalid_argument(\"\
    shape\");\n  }\n  AdjacentSquareEdits out{\n      0, std::vector<std::vector<std::int64_t>>(h\
    \ - 1, std::vector<std::int64_t>(w - 1))};\n  std::vector<std::int64_t> row(w);\n\
    \  bool count_overflow = false;\n  // For each row convolution, strip the pair\
    \ of adjacent rows first;\n  // strip adjacent columns next. Each intermediate\
    \ is an alternating sum\n  // of at most H or HW differences of int32s (cell count\
    \ < INT_MAX).\n  for (int i = 0; i < h; ++i) {\n    std::int64_t left = 0;\n \
    \   for (int j = 0; j < w; ++j) {\n      row[j] = std::int64_t(b[i][j]) - a[i][j]\
    \ - row[j];\n      std::int64_t x = row[j] - left;\n      left = x;\n      if\
    \ (i == h - 1 || j == w - 1) {\n        if (x != 0) {\n          return std::nullopt;\n\
    \        }\n        continue;\n      }\n      out.coeff[i][j] = x;\n      auto\
    \ mag = static_cast<std::uint64_t>(x < 0 ? -x : x);\n      if (out.steps > std::numeric_limits<std::uint64_t>::max()\
    \ - mag) {\n        count_overflow = true;\n      } else {\n        out.steps\
    \ += mag;\n      }\n    }\n  }\n  if (count_overflow) {\n    throw std::overflow_error(\"\
    operation count\");\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentSquareUnitEdits.hpp
  requiredBy:
  - tests/sequence_grid2_07.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentSquareUnitEdits.hpp
layout: document
title: "\u96A3\u63A52\xD72\u306B\u540C\u3058\u6574\u6570\u3092\u52A0\u3048\u3066\u76EE\
  \u6A19\u884C\u5217\u306B\u3059\u308B"
---

整数行列2枚に対し、任意の隣接2×2の4セルへ同時に1または−1を加える。初期行列を目標に一致させる最少手数と、同じ場所の連続操作をまとめた操作表を求める。

## API

`adjacent_square_unit_edits(a,b)`。同形の32ビット整数盤。最少手数は符号なし64ビット、符号付きの操作表は64ビット。収まらないときは例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AdjacentSquareUnitEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=adjacent_square_unit_edits({{1,0},{0,0}},{{4,3},{3,3}});
    assert(p&&p->steps==3);
}
~~~
{% endraw %}

## 正当性

セル(i,j)に寄与する2×2のうち、左上が(i,j)以外のものは行優先で既に決定している。したがってそこでの符号付き回数は強制される。最終行・列で不整合が出れば不可能。各場所の正味回数は一意で、逆符号の相殺は余分なので絶対値和が最少となる。

## 計算量・制約

非空盤で時間 $O(HW)$、領域 $O(HW)$（操作表込み）。入力の両寸法は正。
