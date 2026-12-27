---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_35.cpp
    title: tests/sequence_grid2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_35_samples.cpp
    title: tests/sequence_grid2_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TurningTubeLetterTrace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TurningTubeLetterTrace.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TurningTubeLetterTrace.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TurningTubeLetterTrace.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TurningTubeLetterTrace.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct TubeTrace {\n  std::string letters;\n  int cells;\n};\ninline std::optional<TubeTrace>\
    \ turning_tube_letter_trace(const std::vector<std::string> &a) {\n  auto [h, w]\
    \ = detail::shape(a);\n  if (!h || !w) {\n    return {};\n  }\n  for (auto &row\
    \ : a) {\n    for (char ch : row) {\n      if (ch != ' ' && ch != '|' && ch !=\
    \ '-' && ch != '+' && !(ch >= 'A' && ch <= 'Z')) {\n        throw std::invalid_argument(\"\
    tube cell\");\n      }\n    }\n  }\n  int c = -1;\n  for (int j = 0; j < w; ++j)\
    \ {\n    if (a[0][j] != ' ') {\n      if (c >= 0) {\n        return {};\n    \
    \  }\n      c = j;\n    }\n  }\n  if (c < 0) {\n    return {};\n  }\n  int r =\
    \ 0, d = 2;\n  TubeTrace out{\"\", 0};\n  std::vector<unsigned char> seen(h *\
    \ w);\n  auto usable = [&](int y, int x) { return y >= 0 && x >= 0 && y < h &&\
    \ x < w && a[y][x] != ' '; };\n  while (usable(r, c)) {\n    if (seen[r * w +\
    \ c] >> d & 1) {\n      return {};\n    }\n    seen[r * w + c] |= 1 << d;\n  \
    \  if (out.cells == INT32_MAX) {\n      throw std::overflow_error(\"trace length\"\
    );\n    }\n    ++out.cells;\n    char ch = a[r][c];\n    if (ch >= 'A' && ch <=\
    \ 'Z') {\n      out.letters += ch;\n    }\n    if (ch == '+') {\n      int nd\
    \ = -1;\n      for (int z : {(d + 1) % 4, (d + 3) % 4}) {\n        if (usable(r\
    \ + detail::dr[z], c + detail::dc[z])) {\n          if (nd >= 0) {\n         \
    \   return {};\n          }\n          nd = z;\n        }\n      }\n      if (nd\
    \ < 0) {\n        return {};\n      }\n      d = nd;\n    }\n    r += detail::dr[d];\n\
    \    c += detail::dc[d];\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TurningTubeLetterTrace.hpp
  requiredBy:
  - tests/sequence_grid2_35_samples.cpp
  - tests/sequence_grid2_35.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TurningTubeLetterTrace.hpp
layout: document
title: "\u4EA4\u5DEE\u3067\u306F\u76F4\u9032\u3057\u66F2\u304C\u308A\u5370\u3067\u3060\
  \u3051\u6298\u308C\u308B\u7DDA\u8DEF\u56F3\u306E\u6587\u5B57\u3092\u8AAD\u3080"
---

空白・線・英大文字・曲がり印+の盤を上辺の入口から下向きに辿る。通常は直進し、+で左右にあるただ一つの線へ曲がる。通過する文字とセル数を求める。

## API

`turning_tube_letter_trace(board)`。空白は空所。歩数は入口と末尾を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TurningTubeLetterTrace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=turning_tube_letter_trace({"| ","A ","+B"}); assert(p && p->letters=="AB" && p->cells==4);
}
~~~
{% endraw %}

## 正当性

各(位置,進行方向)に次の状態は高々一つしかない。曲がり印以外では交差を含めて向きを保ち、同一状態の再訪時は以後も同じ過程が繰り返す。

## 計算量・制約

時間・空間ともに $O(HW)$。
