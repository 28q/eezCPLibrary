---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_21.cpp
    title: tests/sequence_grid2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_21_samples.cpp
    title: tests/sequence_grid2_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BitwiseMarginBoard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BitwiseMarginBoard.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BitwiseMarginBoard.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BitwiseMarginBoard.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BitwiseMarginBoard.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<std::vector<std::uint64_t>>>\nbitwise_margin_board(const\
    \ std::string &ro, const std::string &co,\n                     const std::vector<std::uint64_t>\
    \ &rt, const std::vector<std::uint64_t> &ct) {\n  if (ro.empty() || co.empty()\
    \ || ro.size() != rt.size() || co.size() != ct.size() ||\n      ro.size() > std::size_t(std::numeric_limits<int>::max()\
    \ - 1) / co.size()) {\n    throw std::invalid_argument(\"margin sizes\");\n  }\n\
    \  for (char x : ro + co) {\n    if (x != 'A' && x != 'O') {\n      throw std::invalid_argument(\"\
    operation\");\n    }\n  }\n  int h = ro.size(), w = co.size();\n  using U = std::uint64_t;\n\
    \  std::vector<std::vector<U>> out(h, std::vector<U>(w));\n  for (int k = 0; k\
    \ < 64; ++k) {\n    std::vector<int> rv(h), cv(w), fr, fc;\n    for (int r = 0;\
    \ r < h; ++r) {\n      rv[r] = (rt[r] >> k) & 1;\n      if (rv[r] == (ro[r] ==\
    \ 'O')) {\n        fr.push_back(r);\n      }\n    }\n    for (int c = 0; c < w;\
    \ ++c) {\n      cv[c] = (ct[c] >> k) & 1;\n      if (cv[c] == (co[c] == 'O'))\
    \ {\n        fc.push_back(c);\n      }\n    }\n    std::vector<int> a(h * w, -1);\n\
    \    std::vector<bool> rowok(h), colok(w);\n    auto put = [&](int r, int c, int\
    \ x) {\n      a[r * w + c] = x;\n      if (rv[r] == x) {\n        rowok[r] = true;\n\
    \      }\n      if (cv[c] == x) {\n        colok[c] = true;\n      }\n    };\n\
    \    for (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n    \
    \    bool rowfixed = rv[r] != (ro[r] == 'O'), colfixed = cv[c] != (co[c] == 'O');\n\
    \        if (rowfixed && colfixed && rv[r] != cv[c]) {\n          return std::nullopt;\n\
    \        }\n        if (rowfixed || colfixed) {\n          put(r, c, rowfixed\
    \ ? rv[r] : cv[c]);\n        }\n      }\n    }\n    if (fr.size() >= 2 && fc.size()\
    \ >= 2) {\n      for (std::size_t i = 0; i < fr.size(); ++i) {\n        for (std::size_t\
    \ j = 0; j < fc.size(); ++j) {\n          put(fr[i], fc[j], (i + j) % 2);\n  \
    \      }\n      }\n    } else if (fr.size() == 1) {\n      int r = fr[0];\n  \
    \    for (int c : fc) {\n        put(r, c, colok[c] ? rv[r] : cv[c]);\n      }\n\
    \    } else if (fc.size() == 1) {\n      int c = fc[0];\n      for (int r : fr)\
    \ {\n        put(r, c, rowok[r] ? cv[c] : rv[r]);\n      }\n    }\n    if (std::find(rowok.begin(),\
    \ rowok.end(), false) != rowok.end() ||\n        std::find(colok.begin(), colok.end(),\
    \ false) != colok.end()) {\n      return std::nullopt;\n    }\n    for (int r\
    \ = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n        if (a[r * w\
    \ + c]) {\n          out[r][c] |= U(1) << k;\n        }\n      }\n    }\n  }\n\
    \  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BitwiseMarginBoard.hpp
  requiredBy:
  - tests/sequence_grid2_21_samples.cpp
  - tests/sequence_grid2_21.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BitwiseMarginBoard.hpp
layout: document
title: "\u884C\u5217\u5225\u306EAND\u30FBOR\u76EE\u6A19\u306B\u4E00\u81F4\u3059\u308B\
  64\u30D3\u30C3\u30C8\u76E4\u3092\u69CB\u6210\u3059\u308B"
---

各行・各列に指定された演算（ビットANDまたはOR）で集約すると指定値になる、符号なし64ビット整数の長方形盤を一つ求める。

## API

`bitwise_margin_board(row_op, col_op, row_target, col_target)`。演算は A/O。行数・列数とも正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BitwiseMarginBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto m=bitwise_margin_board("AO","OA",{0,1},{1,0}); assert(m);
}
~~~
{% endraw %}

## 正当性

各ビットで AND=1・OR=0 の線は全セルを強制し、それ以外は指定ビットを少なくとも一つ要求する。強制値が衝突すれば不可能。自由な行列がともに2本以上なら市松模様で各線を両色にする。自由行が1本だけなら、各列の要求が未達ならその値、達成済みならその行の要求値を割り当てる。自由列1本も対称で、最後に全線の集約を照合する。

## 計算量・制約

時間 $O(64HW)$、空間 $O(HW)$。ビット間には依存がない。
