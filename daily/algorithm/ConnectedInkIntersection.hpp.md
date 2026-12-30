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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedInkIntersection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedInkIntersection.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedInkIntersection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedInkIntersection.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board {\n\
    inline std::pair<Bits, Bits> connected_ink_intersection(const Bits &ink) {\n \
    \   auto [h, w] = detail::bits(ink);\n    if (h < 3 || w < 3)\n        throw std::invalid_argument(\"\
    need interior\");\n    Bits a = ink, b = ink;\n    for (int i = 0; i < h; ++i)\n\
    \        for (int j = 0; j < w; ++j) {\n            if ((i == 0 || j == 0 || i\
    \ == h - 1 || j == w - 1) && ink[i][j] == '1')\n                throw std::invalid_argument(\"\
    border must be blank\");\n            bool spine = j == 0 || (j != w - 1 && i\
    \ % 2 == 0);\n            (spine ? a : b)[i][j] = '1';\n        }\n    return\
    \ {a, b};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConnectedInkIntersection.hpp
  requiredBy:
  - tests/sequence_grid_08.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConnectedInkIntersection.hpp
layout: document
title: "\u4E8C\u3064\u306E\u56DB\u9023\u7D50\u4E8C\u5024\u96C6\u5408\u306E\u7A4D\u96C6\
  \u5408\u3092\u6307\u5B9A\u3059\u308B\u69CB\u6210"
---

境界が白い二値盤 $P$ に対し、それぞれの黒マス集合が上下左右に連結で、黒マスの共通部分がちょうど $P$ となる二枚を構成する。

## API

`connected_ink_intersection(P)`（名前空間 `eez::daily::board`）

`'1'` が黒。両辺 3 以上、境界は全て `'0'` とする。それ以外は入力エラー。返値の `first` と `second` が二枚。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ConnectedInkIntersection.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto [a,b]=connected_ink_intersection({"000","010","000"}); assert(a[1][1]=='1' && b[1][1]=='1');
}
~~~
{% endraw %}

## 判定の根拠

赤の左端の背骨と偶数行の歯、青の右端と奇数行の歯で重ならない櫛を作る。内部の歯には上下に反対色の歯があるため、元の黒点を両側に足しても各色の連結性を壊さない。

## 計算量と契約

時間・返値領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
