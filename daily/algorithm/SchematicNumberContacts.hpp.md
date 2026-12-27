---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_36.cpp
    title: tests/sequence_grid2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_36_samples.cpp
    title: tests/sequence_grid2_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SchematicNumberContacts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SchematicNumberContacts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SchematicNumberContacts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SchematicNumberContacts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SchematicNumberContacts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct SchematicContactNumber {\n  int row, begin, end;\n  std::uint64_t\
    \ value;\n};\nstruct SchematicNumberMap {\n  std::vector<SchematicContactNumber>\
    \ numbers;\n  std::map<std::pair<int, int>, std::vector<int>> symbols;\n  std::uint64_t\
    \ sum = 0;\n};\ninline SchematicNumberMap schematic_number_contacts(const std::vector<std::string>\
    \ &a) {\n  auto [h, w] = detail::shape(a);\n  auto digit = [](char c) { return\
    \ c >= '0' && c <= '9'; };\n  SchematicNumberMap out;\n  for (int r = 0; r < h;\
    \ ++r) {\n    for (int j = 0; j < w;) {\n      if (!digit(a[r][j])) {\n      \
    \  ++j;\n        continue;\n      }\n      int l = j;\n      std::uint64_t val\
    \ = 0;\n      while (j < w && digit(a[r][j])) {\n        int d = a[r][j++] - '0';\n\
    \        if (val > (UINT64_MAX - d) / 10) {\n          throw std::overflow_error(\"\
    number\");\n        }\n        val = 10 * val + d;\n      }\n      int id = out.numbers.size();\n\
    \      out.numbers.push_back({r, l, j, val});\n      bool any = false;\n     \
    \ for (int y = std::max(0, r - 1); y <= std::min(h - 1, r + 1); ++y) {\n     \
    \   for (int x = std::max(0, l - 1); x <= std::min(w - 1, j); ++x) {\n       \
    \   if (a[y][x] != '.' && !digit(a[y][x])) {\n            out.symbols[{y, x}].push_back(id);\n\
    \            any = true;\n          }\n        }\n      }\n      if (any) {\n\
    \        if (out.sum > UINT64_MAX - val) {\n          throw std::overflow_error(\"\
    contact sum\");\n        }\n        out.sum += val;\n      }\n    }\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SchematicNumberContacts.hpp
  requiredBy:
  - tests/sequence_grid2_36_samples.cpp
  - tests/sequence_grid2_36.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SchematicNumberContacts.hpp
layout: document
title: "\u56F3\u9762\u306E\u5404\u8A18\u53F7\u306B\u96A3\u63A5\u3059\u308B\u6A2A\u66F8\
  \u304D\u6570\u5024\u3092\u4E00\u5EA6\u305A\u3064\u5BFE\u5FDC\u3065\u3051\u308B"
---

数字・空白記号 .・その他の記号からなる盤を与える。各行の最大連続数字列を一つの非負整数と読み、八近傍に各記号がある数値の集合を求める。

## API

`schematic_number_contacts(board)`。数字はASCII。個々の値・出力和のuint64超過を検出。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SchematicNumberContacts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=schematic_number_contacts({"12.","*.3"}); assert(z.sum==12 && z.numbers.size()==2);
}
~~~
{% endraw %}

## 正当性

横方向の連続桁を一度に読んで固有IDを付け、その短冊を囲む一周の矩形を調べる。同一の記号位置はこの数値について一回だけ現れるので、複数桁が接していても同じIDが重複しない。

## 計算量・制約

記号接触数を $K$ として時間 $O(HW+K\log(K+2))$、出力を含む空間 $O(HW)$。
