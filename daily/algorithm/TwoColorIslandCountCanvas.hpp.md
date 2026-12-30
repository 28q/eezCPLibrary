---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_08.cpp
    title: tests/sequence_grid_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorIslandCountCanvas.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorIslandCountCanvas.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorIslandCountCanvas.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorIslandCountCanvas.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board {\n\
    inline Bits two_color_island_count_canvas(int zeros, int ones, int width = 100)\
    \ {\n    if (zeros < 1 || ones < 1 || width < 3 || width > std::numeric_limits<int>::max()\
    \ - 1)\n        throw std::invalid_argument(\"invalid counts or width\");\n  \
    \  int slots = (width - 1) / 2;\n    auto bands = [&](int n) { return (std::int64_t(n)\
    \ - 1 + slots - 1) / slots; };\n    auto a = bands(ones), b = bands(zeros), h\
    \ = 2 * (a + b) + 2;\n    if (h > (std::numeric_limits<int>::max() - 1) / width)\n\
    \        throw std::length_error(\"canvas too large\");\n    Bits g(h, std::string(width,\
    \ '0'));\n    for (int i = 2 * a + 1; i < h; ++i)\n        g[i].assign(width,\
    \ '1');\n    for (int k = 0; k < ones - 1; ++k)\n        g[2 * (k / slots)][1\
    \ + 2 * (k % slots)] = '1';\n    for (int k = 0; k < zeros - 1; ++k)\n       \
    \ g[2 * a + 2 + 2 * (k / slots)][1 + 2 * (k % slots)] = '0';\n    return g;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoColorIslandCountCanvas.hpp
  requiredBy:
  - tests/sequence_grid_08.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoColorIslandCountCanvas.hpp
layout: document
title: "\u4E8C\u5024\u3054\u3068\u306E\u56DB\u9023\u7D50\u6210\u5206\u6570\u3092\u6307\
  \u5B9A\u3057\u305F\u683C\u5B50\u69CB\u6210"
---

正整数 $A,B$ と幅 $W$ に対し、白の四近傍連結成分がちょうど $A$ 個、黒がちょうど $B$ 個の盤を構成する。

## API

`two_color_island_count_canvas(zeros,ones,width=100)`（名前空間 `eez::daily::board`）

`'0'` は白、`'1'` は黒。幅 3 以上、高さは必要分を自動選択。面積上限超過は `length_error`。高さの最小化は行わない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoColorIslandCountCanvas.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto g=two_color_island_count_canvas(2,3,5); assert(g.size()==6 && g[0].size()==5);
}
~~~
{% endraw %}

## 判定の根拠

白地・黒地の二帯を用意し、各帯に逆色の独立した一点島を一個おきに置く。帯の間は単色のままなので一点島同士は接触せず、各背景は縦横につながったまま。

## 計算量と契約

出力の高さを $H$ として時間・返値領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
