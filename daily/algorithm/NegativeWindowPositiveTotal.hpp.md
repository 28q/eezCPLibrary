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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NegativeWindowPositiveTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NegativeWindowPositiveTotal.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NegativeWindowPositiveTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NegativeWindowPositiveTotal.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board {\n\
    inline std::optional<std::vector<std::vector<std::int64_t>>> negative_window_positive_total(int\
    \ h, int w,\n                                                                \
    \                            int a, int b) {\n    detail::positive(h, w);\n  \
    \  detail::positive(a, b);\n    if (a > h || b > w)\n        throw std::invalid_argument(\"\
    window outside board\");\n    if (h % a == 0 && w % b == 0)\n        return std::nullopt;\n\
    \    if (1LL * h * w > std::numeric_limits<int>::max() - 1)\n        throw std::length_error(\"\
    board index limit\");\n    bool rows = h % a != 0;\n    int n = rows ? h : w,\
    \ p = rows ? a : b;\n    std::int64_t x = n / p + 1;\n    std::vector<std::vector<std::int64_t>>\
    \ g(h, std::vector<std::int64_t>(w));\n    for (int i = 0; i < h; ++i)\n     \
    \   for (int j = 0; j < w; ++j)\n            g[i][j] = ((rows ? i : j) % p ==\
    \ p - 1) ? -(p - 1) * x - 1 : x;\n    return g;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NegativeWindowPositiveTotal.hpp
  requiredBy:
  - tests/sequence_grid_08.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NegativeWindowPositiveTotal.hpp
layout: document
title: "\u5168\u4F53\u548C\u304C\u6B63\u304B\u3064\u5168 a\xD7b \u90E8\u5206\u77E9\
  \u5F62\u548C\u304C\u8CA0\u306E\u6574\u6570\u884C\u5217\u69CB\u6210"
---

$H\times W$ の整数盤で、全体和を正、すべての連続 $a\times b$ 領域の和を負にする値の配置を求める。

## API

`negative_window_positive_total(h,w,a,b)`（名前空間 `eez::daily::board`）

各寸法は正で窓は盤に収まること。`nullopt` は数学的に不可能。構成された値は符号付き64ビット。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NegativeWindowPositiveTotal.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=negative_window_positive_total(1,3,1,2); assert(r && (*r)[0][0]+(*r)[0][1]<0);
}
~~~
{% endraw %}

## 判定の根拠

両辺が対応する窓長で割り切れるなら分割して足すと矛盾。割り切れない辺の長さを $L$、窓長を $p$ とする。各周期の最終点を $-(p-1)A-1$、他を $A=\lfloor L/p\rfloor+1$ とすればどの周期和も $-1$、余りは全て正で全体和は正。

## 計算量と契約

不可能なら $O(1)$、可能なら時間・返値領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
