---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_38.cpp
    title: tests/sequence_grid2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_38_samples.cpp
    title: tests/sequence_grid2_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptyLineProjection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonemptyLineProjection.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NonemptyLineProjection.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptyLineProjection.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonemptyLineProjection.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct LineProjection {\n  std::vector<std::string> board;\n  std::vector<int>\
    \ rows, cols;\n};\ninline LineProjection nonempty_line_projection(const std::vector<std::string>\
    \ &a,\n                                               char empty = '.') {\n  auto\
    \ [h, w] = detail::shape(a);\n  std::vector<bool> keep(w);\n  LineProjection z;\n\
    \  for (int r = 0; r < h; ++r) {\n    bool any = false;\n    for (int c = 0; c\
    \ < w; ++c) {\n      if (a[r][c] != empty) {\n        any = true;\n        keep[c]\
    \ = true;\n      }\n    }\n    if (any) {\n      z.rows.push_back(r);\n    }\n\
    \  }\n  for (int c = 0; c < w; ++c) {\n    if (keep[c]) {\n      z.cols.push_back(c);\n\
    \    }\n  }\n  for (int r : z.rows) {\n    std::string v;\n    v.reserve(z.cols.size());\n\
    \    for (auto c : z.cols) {\n      v += a[r][c];\n    }\n    z.board.push_back(std::move(v));\n\
    \  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NonemptyLineProjection.hpp
  requiredBy:
  - tests/sequence_grid2_38_samples.cpp
  - tests/sequence_grid2_38.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonemptyLineProjection.hpp
layout: document
title: "\u7A7A\u884C\u30FB\u7A7A\u5217\u3092\u6D88\u3057\u3066\u5143\u5EA7\u6A19\u3068\
  \u306E\u5BFE\u5FDC\u3092\u8FD4\u3059"
---

指定の空白文字しか持たない行・列を盤面からすべて取り除く。残ったセルの順序を保った圧縮盤と、元の行・列へ戻す写像を求める。

## API

`nonempty_line_projection(board,empty='.')`。空白文字は任意の1バイトを指定可能。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NonemptyLineProjection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::string> b; b.emplace_back("..#"); b.emplace_back("..."); b.emplace_back("A..");
    auto v=nonempty_line_projection(b); assert((v.cols==std::vector<int>{0,2}) && v.board[0]==".#");
}
~~~
{% endraw %}

## 正当性

空行・空列の削除は非空セルを一つも消さない。よって削除の途中で新しく非空行・非空列が空になることはなく、最初に非空セルがある行列だけを一度抽出すればよい。

## 計算量・制約

時間 $O(HW+H+W)$、出力外の空間 $O(H+W)$。
