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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeededAlphabetRectangles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeededAlphabetRectangles.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeededAlphabetRectangles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeededAlphabetRectangles.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\ninline\
    \ Bits seeded_alphabet_rectangles(Bits g) {\n    auto [h, w] = detail::shape(g);\n\
    \    bool seen[26] = {};\n    int first = -1;\n    for (int i = 0; i < h; ++i)\
    \ {\n        int last = -1;\n        for (int j = 0; j < w; ++j)\n           \
    \ if (g[i][j] != '?') {\n                char c = g[i][j];\n                if\
    \ (c < 'A' || c > 'Z' || seen[c - 'A'])\n                    throw std::invalid_argument(\"\
    distinct A-Z seeds required\");\n                seen[c - 'A'] = true;\n     \
    \           last = j;\n            }\n        if (last < 0)\n            continue;\n\
    \        if (first < 0)\n            first = i;\n        char value = '?';\n \
    \       for (char &c : g[i]) {\n            if (c != '?')\n                value\
    \ = c;\n            else if (value != '?')\n                c = value;\n     \
    \   }\n        for (int j = w; j--;) {\n            if (g[i][j] != '?')\n    \
    \            value = g[i][j];\n            else\n                g[i][j] = value;\n\
    \        }\n    }\n    if (first < 0)\n        throw std::invalid_argument(\"\
    at least one seed\");\n    for (int i = 0; i < first; ++i)\n        g[i] = g[first];\n\
    \    for (int i = first + 1; i < h; ++i)\n        if (g[i][0] == '?')\n      \
    \      g[i] = g[i - 1];\n    return g;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SeededAlphabetRectangles.hpp
  requiredBy:
  - tests/sequence_grid_10.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeededAlphabetRectangles.hpp
layout: document
title: "\u4E00\u6587\u5B57\u4E00\u500B\u306E\u7A2E\u304B\u3089\u6587\u5B57\u5225\u306E\
  \u9577\u65B9\u5F62\u9818\u57DF\u3092\u6577\u304D\u8A70\u3081\u308B"
---

互いに異なる英大文字と未記入セルからなる盤で、各文字が元の種を含む一つの軸平行長方形を占めるように全セルを埋める。

## API

`seeded_alphabet_rectangles(P)`（名前空間 `eez::daily::board`）

未記入は `?`、一文字一種かつ種が最低一個必要。入力の既存文字は変えない。長方形の面積を均等化するものではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SeededAlphabetRectangles.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=seeded_alphabet_rectangles({"A?B","???"}); assert(r==Bits({"AAB","AAB"}));
}
~~~
{% endraw %}

## 判定の根拠

種を持つ各行を横に区切って埋める。空の行には最寄りの完成済み行を丸ごと複製する。文字の種は一個ずつなので、ある文字が現れる全行は同じ水平区間の連続した複製になる。

## 計算量と契約

時間 $O(HW)$、返値を除く追加領域 $O(1)$（固定 alphabet）。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
