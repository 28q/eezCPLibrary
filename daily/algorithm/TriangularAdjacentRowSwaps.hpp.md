---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularAdjacentRowSwaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularAdjacentRowSwaps.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularAdjacentRowSwaps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularAdjacentRowSwaps.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <numeric>\nnamespace eez::daily::board\
    \ {\nstruct RowLift {\n    int from, to;\n}; // repeatedly swap current row from\
    \ upwards to to\nstruct TriangleRowPlan {\n    std::int64_t swaps;\n    std::vector<RowLift>\
    \ lifts;\n};\n// Arrange the rows of a binary square matrix until all entries\
    \ strictly above the main diagonal are zero.\ninline std::optional<TriangleRowPlan>\
    \ triangular_adjacent_row_swaps(const Bits &p) {\n    auto [h, w] = detail::bits(p);\n\
    \    if (h != w)\n        return {};\n    std::vector<int> last(h, -1), order(h);\n\
    \    std::iota(order.begin(), order.end(), 0);\n    for (int i = 0; i < h; ++i)\n\
    \        for (int j = 0; j < w; ++j)\n            if (p[i][j] == '1')\n      \
    \          last[i] = j;\n    TriangleRowPlan out{0, {}};\n    for (int i = 0;\
    \ i < h; ++i) {\n        int t = i;\n        while (t < h && last[order[t]] >\
    \ i)\n            ++t;\n        if (t == h)\n            return {};\n        if\
    \ (t == i)\n            continue;\n        out.swaps += t - i;\n        out.lifts.push_back({t,\
    \ i});\n        std::rotate(order.begin() + i, order.begin() + t, order.begin()\
    \ + t + 1);\n    }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TriangularAdjacentRowSwaps.hpp
  requiredBy:
  - tests/sequence_grid_05.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TriangularAdjacentRowSwaps.hpp
layout: document
title: "\u96A3\u63A5\u884C\u4EA4\u63DB\u3067\u4E0A\u4E09\u89D2\u90E8\u5206\u3092\u96F6\
  \u306B\u3059\u308B"
---

二値正方行列に対し、隣り合う二行の交換だけで、主対角線より厳密に上のすべてのセルを 0 にする最小交換数を求める。

## API

`triangular_adjacent_row_swaps(p)`（名前空間 `eez::daily::board`）

`optional<TriangleRowPlan>`。`swaps` に最小回数。`lifts` の `{from,to}` は**現在の行番号** `from` を隣接交換で `to` まで浮上させる一括命令。非正方・不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TriangularAdjacentRowSwaps.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=triangular_adjacent_row_swaps({"01","10"});
    assert(p && p->swaps==1);
}
~~~
{% endraw %}

## 判定の根拠

位置 $i$ へ置ける行は、最後の 1 の列番号が $i$ 以下のものだけ。上から処理し、まだ残る中で最初に置ける行を引き上げる。より後の適格行を先に選ぶ解では、二つの適格行の最終位置を交換しても後方の条件は緩いので合法で、現在順と逆の交差を取り除ける。これを繰り返せば貪欲順が最小。

## 計算量と契約

時間 $O(N^2)$、追加空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
