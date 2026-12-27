---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_32.cpp
    title: tests/sequence_grid2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_32_samples.cpp
    title: tests/sequence_grid2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquareSumBudgetWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareSumBudgetWindow.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SquareSumBudgetWindow.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareSumBudgetWindow.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareSumBudgetWindow.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct BudgetSquare {\n  int size;\n  std::optional<Cell> first;\n};\ninline\
    \ BudgetSquare square_sum_budget_window(const Matrix &a, std::int64_t budget)\
    \ {\n  auto [h, w] = detail::shape(a);\n  using I = std::int64_t;\n  std::vector<std::vector<I>>\
    \ p(h + 1, std::vector<I>(w + 1));\n  BudgetSquare out{0, {}};\n  for (int r =\
    \ 1; r <= h; ++r) {\n    I sum = 0;\n    for (int c = 1; c <= w; ++c) {\n    \
    \  if (a[r - 1][c - 1] < 0) {\n        throw std::invalid_argument(\"negative\
    \ cell\");\n      }\n      sum += a[r - 1][c - 1];\n      p[r][c] = p[r - 1][c]\
    \ + sum;\n      int d = out.size + 1;\n      if (d <= r && d <= c && p[r][c] -\
    \ p[r - d][c] - p[r][c - d] + p[r - d][c - d] <= budget) {\n        out = {d,\
    \ Cell{r - d, c - d}};\n      }\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SquareSumBudgetWindow.hpp
  requiredBy:
  - tests/sequence_grid2_32.cpp
  - tests/sequence_grid2_32_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquareSumBudgetWindow.hpp
layout: document
title: "\u5408\u8A08\u304C\u4E88\u7B97\u3092\u8D85\u3048\u306A\u3044\u975E\u8CA0\u6B63\
  \u65B9\u5F62\u306E\u6700\u5927\u8FBA\u9577"
---

非負整数盤と予算Bに対し、セル和がB以下の正方形部分盤の最大辺長、およびその左上を一つ求める。

## API

`square_sum_budget_window(matrix,budget)`。負のセルは不可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareSumBudgetWindow.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=square_sum_budget_window({{1,1},{1,1}},4); assert(v.size==2 && (v.first==Cell{0,0}));
}
~~~
{% endraw %}

## 正当性

行優先で右下座標を走査する。現在の記録 L より大きな正方形がこの位置で初めて見つかるなら、左上側の辺長1小さい正方形は既に走査しており、その和は非負性により予算以下。したがって記録を L+1 だけ試せば十分。和は二次元累積和で取得する。

## 計算量・制約

時間・空間ともに $O(HW)$。
