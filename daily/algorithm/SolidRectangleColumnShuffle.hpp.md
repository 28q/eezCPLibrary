---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_10.cpp
    title: tests/sequence_grid_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SolidRectangleColumnShuffle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SolidRectangleColumnShuffle.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SolidRectangleColumnShuffle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SolidRectangleColumnShuffle.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ SolidShufflePlan {\n    int area, top, bottom, width;\n    std::vector<int>\
    \ columns;\n};\ninline SolidShufflePlan solid_rectangle_column_shuffle(const Bits\
    \ &g) {\n    auto [h, w] = detail::bits(g);\n    std::vector<int> height(w), index(w);\n\
    \    for (int j = 0; j < w; ++j)\n        index[j] = j;\n    SolidShufflePlan\
    \ out{0, 0, 0, 0, index};\n    for (int i = 0; i < h; ++i) {\n        for (int\
    \ j = 0; j < w; ++j)\n            height[j] = g[i][j] == '1' ? height[j] + 1 :\
    \ 0;\n        std::sort(index.begin(), index.end(), [&](int a, int b) { return\
    \ height[a] > height[b]; });\n        int best = out.area, len = 0, high = 0;\n\
    \        for (int j = 0; j < w; ++j) {\n            int k = (j + 1) * height[index[j]];\n\
    \            if (k > best) {\n                best = k;\n                len =\
    \ j + 1;\n                high = height[index[j]];\n            }\n        }\n\
    \        if (len)\n            out = {best, i + 1 - high, i + 1, len, index};\n\
    \    }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SolidRectangleColumnShuffle.hpp
  requiredBy:
  - tests/sequence_grid_10.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SolidRectangleColumnShuffle.hpp
layout: document
title: "\u4E00\u5EA6\u3060\u3051\u5217\u3092\u4E26\u3079\u66FF\u3048\u305F\u76E4\u306E\
  \u6700\u5927\u5168\u9ED2\u9577\u65B9\u5F62"
---

二値盤の列に同じ一つの順列を全行で適用する。並べ替え後に作れる黒だけの最大面積長方形と、具体的な列順を求める。

## API

`solid_rectangle_column_shuffle(P)`（名前空間 `eez::daily::board`）

`columns[j]` は新しい列 $j$ に置く元の列。半開行区間 `[top,bottom)` と列区間 `[0,width)` が証拠。盤が全白なら面積0。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SolidRectangleColumnShuffle.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=solid_rectangle_column_shuffle({"101","111"}); assert(p.area==4);
}
~~~
{% endraw %}

## 判定の根拠

下端を固定し各列に連続する黒の高さを求める。高さ上位 $k$ 列を左に並べれば、幅 $k$ の最良値はその最小高さとの積。全ての下端と幅を比較し、一つの達成順列を保存する。

## 計算量と契約

時間 $O(HW\log(W+1))$、返値を含む追加領域 $O(W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
