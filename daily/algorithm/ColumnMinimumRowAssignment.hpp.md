---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_06.cpp
    title: tests/sequence_grid2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnMinimumRowAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnMinimumRowAssignment.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ColumnMinimumRowAssignment.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnMinimumRowAssignment.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnMinimumRowAssignment.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ColumnMinimumPlan {\n  std::int64_t minimum_sum;\n  Matrix board;\n\
    };\ninline ColumnMinimumPlan column_minimum_row_assignment(const Matrix &a) {\n\
    \  auto [h, w] = detail::shape(a);\n  if (!h || !w) {\n    throw std::invalid_argument(\"\
    empty\");\n  }\n  int n = h * w;\n  std::vector<int> order(n);\n  for (int v =\
    \ 0; v < n; ++v) {\n    order[v] = v;\n  }\n  std::sort(order.begin(), order.end(),\
    \ [&](int u, int v) {\n    return std::pair{a[u / w][u % w], u} < std::pair{a[v\
    \ / w][v % w], v};\n  });\n  std::vector<bool> used(n), filled(n);\n  Matrix out(h,\
    \ std::vector<std::int32_t>(w));\n  std::int64_t ans = 0;\n  for (int j = 0; j\
    \ < w; ++j) {\n    int v = order[j], i = v / w;\n    used[v] = true;\n    filled[i\
    \ * w + j] = true;\n    out[i][j] = a[i][v % w];\n    ans += out[i][j];\n  }\n\
    \  for (int i = 0; i < h; ++i) {\n    int c = 0;\n    for (int j = 0; j < w; ++j)\
    \ {\n      if (!used[i * w + j]) {\n        while (filled[i * w + c]) {\n    \
    \      ++c;\n        }\n        out[i][c++] = a[i][j];\n      }\n    }\n  }\n\
    \  return {ans, std::move(out)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ColumnMinimumRowAssignment.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColumnMinimumRowAssignment.hpp
layout: document
title: "\u884C\u5185\u4EA4\u63DB\u3067\u5404\u5217\u306E\u6700\u5C0F\u5024\u306E\u7DCF\
  \u548C\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

整数行列の各行を独立に並べ替える。完成した各列について最小値を一つずつ足した値が最小になる行列と、その総和を求める。

## API

`column_minimum_row_assignment(a)`。縦横正。重複値・負数も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColumnMinimumRowAssignment.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=column_minimum_row_assignment({{1,2},{9,8}});
    assert(r.minimum_sum==3);
}
~~~
{% endraw %}

## 正当性

各列の最小値を達成するセルは異なるので、全セル中で小さい方から W 個の総和が下限。W個を1個ずつ別々の列へ固定し、各行内の未配置値を空きへ詰めれば、選ばれていない値は下限の W 個以上なので達成する。

## 計算量・制約

$N=HW$。時間 $O(N\log N)$、領域 $O(N)$。
