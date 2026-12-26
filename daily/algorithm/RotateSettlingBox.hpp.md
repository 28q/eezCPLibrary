---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_04.cpp
    title: tests/sequence_grid2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_04_samples.cpp
    title: tests/sequence_grid2_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RotateSettlingBox.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotateSettlingBox.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RotateSettlingBox.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RotateSettlingBox.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotateSettlingBox.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Bits rotate_settling_box(const Bits &box) {\n  auto [h, w] = detail::shape(box);\n\
    \  if (!h || !w) {\n    throw std::invalid_argument(\"empty\");\n  }\n  Bits out(w,\
    \ std::string(h, '.'));\n  for (int i = 0; i < h; ++i) {\n    int vacant = w -\
    \ 1;\n    for (int j = w - 1; j >= 0; --j) {\n      switch (box[i][j]) {\n   \
    \   case '*':\n        out[j][h - 1 - i] = '*';\n        vacant = j - 1;\n   \
    \     break;\n      case '#':\n        out[vacant--][h - 1 - i] = '#';\n     \
    \   break;\n      case '.':\n        break;\n      default:\n        throw std::invalid_argument(\"\
    bad box\");\n      }\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RotateSettlingBox.hpp
  requiredBy:
  - tests/sequence_grid2_04.cpp
  - tests/sequence_grid2_04_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RotateSettlingBox.hpp
layout: document
title: "\u7BB1\u3092\u6642\u8A08\u56DE\u308A\u306B\u56DE\u3057\u3066\u77F3\u3092\u969C\
  \u5BB3\u7269\u307E\u3067\u843D\u3068\u3059"
---

石・固定された障害物・空きセルからなる箱を90度時計回りに回す。石が同時に下へ落ちて停止した配置を求める。

## API

`rotate_settling_box(box)`。石 `#`、障害物 `*`、空き `.`。縦横正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotateSettlingBox.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((rotate_settling_box({"#.*","#.."})==Bits{"..",".#","#*"}));
}
~~~
{% endraw %}

## 正当性

回転後の下は回転前の右と一致する。各行の障害物で区切った部分ごとに石を右詰めし、各セルの回転後座標に直接出力すれば、障害物で支えられて止まる配置を得る。

## 計算量・制約

時間 $O(HW)$、出力以外の追加領域 $O(1)$。
