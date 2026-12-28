---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_44.cpp
    title: tests/sequence_grid2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_44_samples.cpp
    title: tests/sequence_grid2_44_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeLineRotationPuzzle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeLineRotationPuzzle.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThreeLineRotationPuzzle.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeLineRotationPuzzle.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeLineRotationPuzzle.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\n\
    namespace eez::daily::board {\nnamespace three_rotation_detail {\nusing A = std::array<int,\
    \ 9>;\ninline int index(const A &a) {\n  int k = 0;\n  for (int i = 0; i < 9;\
    \ ++i) {\n    int s = 0;\n    for (int j = i + 1; j < 9; ++j) {\n      s += a[j]\
    \ < a[i];\n    }\n    k = k * (9 - i) + s;\n  }\n  return k;\n}\ninline void step(A\
    \ &a, int d, bool inv) {\n  int i = d < 3 ? 3 * d : d - 3, j = i + (d < 3 ? 1\
    \ : 3), k = j + (d < 3 ? 1 : 3);\n  if ((d >= 3) != inv) {\n    int t = a[i];\n\
    \    a[i] = a[j];\n    a[j] = a[k];\n    a[k] = t;\n  } else {\n    int t = a[k];\n\
    \    a[k] = a[j];\n    a[j] = a[i];\n    a[i] = t;\n  }\n}\ninline const std::vector<signed\
    \ char> &table() {\n  static const auto d = []() {\n    std::vector<signed char>\
    \ parent(362880, -1);\n    std::vector<A> q{A{1, 2, 3, 4, 5, 6, 7, 8, 9}};\n \
    \   parent[0] = 6;\n    for (std::size_t i = 0; i < q.size(); ++i) {\n      for\
    \ (int t = 0; t < 6; ++t) {\n        auto a = q[i];\n        step(a, t, true);\n\
    \        int k = index(a);\n        if (parent[k] < 0) {\n          parent[k]\
    \ = static_cast<signed char>(t);\n          q.push_back(a);\n        }\n     \
    \ }\n    }\n    return parent;\n  }();\n  return d;\n}\n} // namespace three_rotation_detail\n\
    inline std::optional<std::vector<int>> three_line_rotation_puzzle(std::array<int,\
    \ 9> a) {\n  std::array<bool, 10> seen{};\n  for (int v : a) {\n    if (v < 1\
    \ || v > 9 || seen[v]) {\n      throw std::invalid_argument(\"permutation\");\n\
    \    }\n    seen[v] = true;\n  }\n  const auto &d = three_rotation_detail::table();\n\
    \  int k = three_rotation_detail::index(a);\n  if (d[k] < 0) {\n    return {};\n\
    \  }\n  std::vector<int> q;\n  while (k) {\n    int t = d[k];\n    q.push_back(t);\n\
    \    three_rotation_detail::step(a, t, false);\n    k = three_rotation_detail::index(a);\n\
    \  }\n  return q;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeLineRotationPuzzle.hpp
  requiredBy:
  - tests/sequence_grid2_44.cpp
  - tests/sequence_grid2_44_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeLineRotationPuzzle.hpp
layout: document
title: "\u5404\u884C\u306E\u53F3\u5FAA\u74B0\u3068\u5404\u5217\u306E\u4E0A\u5FAA\u74B0\
  \u30673\xD73\u76E4\u3092\u6574\u5217\u3059\u308B\u6700\u77ED\u624B\u9806\u3092\u6C42\
  \u3081\u308B"
---

1..9が一度ずつ載った3×3盤に対し、任意の行を右に一つ循環するか、任意の列を上に一つ循環する。行優先昇順に整列する最短操作列を求める。

## API

`three_line_rotation_puzzle(state)`。戻り値の0..2は行の右循環、3..5は列の上循環。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeLineRotationPuzzle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::array<int,9>b{3,1,2,4,5,6,7,8,9};assert(three_line_rotation_puzzle(b)->size()==2);
}
~~~
{% endraw %}

## 正当性

整列済み盤から逆操作のみで幅優先探索する。最初の発見で記録した順操作をたどると最短解になり、探索で現れない順列は到達不能。

## 計算量・制約

全順列数 $S=9!$、初回のみ $O(S\cdot9^2)$ 時間、表 $O(S)$、照会は出力長 $L$ に対し $O((L+1)9^2)$。
