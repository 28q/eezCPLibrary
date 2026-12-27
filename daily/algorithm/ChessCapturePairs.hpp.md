---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_31.cpp
    title: tests/sequence_grid2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_31_samples.cpp
    title: tests/sequence_grid2_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ChessCapturePairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChessCapturePairs.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ChessCapturePairs.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ChessCapturePairs.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChessCapturePairs.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<std::pair<Cell, Cell>> chess_capture_pairs(const Bits\
    \ &a) {\n  if (detail::shape(a) != detail::Shape{8, 8}) {\n    throw std::invalid_argument(\"\
    chess size\");\n  }\n  const std::string legal = \".KQRBNP\";\n  for (auto &r\
    \ : a) {\n    for (char v : r) {\n      if (legal.find(v) == std::string::npos)\
    \ {\n        throw std::invalid_argument(\"piece\");\n      }\n    }\n  }\n  std::vector<std::pair<Cell,\
    \ Cell>> out;\n  for (int i = 0; i < 64; ++i) {\n    for (int j = 0; j < 64; ++j)\
    \ {\n      if (i != j && a[j / 8][j % 8] != '.') {\n        int dy = j / 8 - i\
    \ / 8, dx = j % 8 - i % 8, y = std::abs(dy), x = std::abs(dx);\n        char u\
    \ = a[i / 8][i % 8];\n        bool ok = false;\n        switch (u) {\n       \
    \ case 'K':\n          ok = std::max(y, x) == 1;\n          break;\n        case\
    \ 'N':\n          ok = (y * x == 2);\n          break;\n        case 'P':\n  \
    \        ok = dy == 1 && x == 1;\n          break;\n        case 'Q':\n      \
    \  case 'R':\n        case 'B': {\n          bool diag = y == x, line = x == 0\
    \ || y == 0;\n          ok = (diag && u != 'R') || (line && u != 'B');\n     \
    \     if (ok) {\n            int sy = (dy > 0) - (dy < 0), sx = (dx > 0) - (dx\
    \ < 0);\n            for (int k = 1; k < std::max(x, y); ++k) {\n            \
    \  if (a[i / 8 + sy * k][i % 8 + sx * k] != '.') {\n                ok = false;\n\
    \                break;\n              }\n            }\n          }\n       \
    \   break;\n        }\n        default:\n          break;\n        }\n       \
    \ if (ok) {\n          out.push_back({{i / 8, i % 8}, {j / 8, j % 8}});\n    \
    \    }\n      }\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ChessCapturePairs.hpp
  requiredBy:
  - tests/sequence_grid2_31.cpp
  - tests/sequence_grid2_31_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ChessCapturePairs.hpp
layout: document
title: "\u6DF7\u5728\u3059\u308B\u99D2\u306E\u914D\u7F6E\u304B\u3089\u4E00\u624B\u3067\
  \u6355\u7372\u3067\u304D\u308B\u6709\u5411\u5BFE\u3092\u5217\u6319\u3059\u308B"
---

8×8盤に各種類のチェス駒を置いた配置に対し、他の駒を飛び越えられない長距離駒と通常の単手移動規則で、攻める駒と攻められる駒の全有向対を求める。

## API

`chess_capture_pairs(board)`。空きは .、駒は KQRBNP、ポーンは行番号が増える向きに取る。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ChessCapturePairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b(8,std::string(8,'.')); b[0][0]='P'; b[1][1]='K'; assert(chess_capture_pairs(b).size()==2);
}
~~~
{% endraw %}

## 正当性

候補の二駒がその種類の移動形に合うかを分類する。直線または対角線の長距離駒では開線分に第三の駒がなければ捕獲可能。相互に攻め合える場合は向きの異なる2対である。

## 計算量・制約

固定8×8なので時間・追加空間は $O(1)$。
