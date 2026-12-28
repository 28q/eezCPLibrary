---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_43.cpp
    title: tests/sequence_grid2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_43_samples.cpp
    title: tests/sequence_grid2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaxCoordinateSteps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxCoordinateSteps.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaxCoordinateSteps.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxCoordinateSteps.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxCoordinateSteps.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<Cell>> max_coordinate_steps(Cell s, Cell\
    \ t) {\n  if (s.r < 0 || s.c < 0 || t.r < 0 || t.c < 0) {\n    throw std::invalid_argument(\"\
    nonnegative\");\n  }\n  std::vector<Cell> cur;\n  std::optional<std::vector<Cell>>\
    \ ans;\n  auto dfs = [&](auto &&self, Cell p) -> void {\n    if (p.r < s.r ||\
    \ p.c < s.c) {\n      return;\n    }\n    cur.push_back(p);\n    if (p == s) {\n\
    \      if (!ans || ans->size() > cur.size()) {\n        ans = std::vector<Cell>(cur.rbegin(),\
    \ cur.rend());\n      }\n    } else if (p.r == p.c) {\n      if (p.r) {\n    \
    \    self(self, {p.r, 0});\n        self(self, {0, p.c});\n      }\n    } else\
    \ {\n      bool row = p.r > p.c;\n      int x = std::max(p.r, p.c), y = std::min(p.r,\
    \ p.c), v = -1;\n      if (std::int64_t(x) <= 2LL * y) {\n        v = x - y;\n\
    \      } else if (!(x % 2)) {\n        v = x / 2;\n      }\n      if (v >= 0)\
    \ {\n        self(self, row ? Cell{v, y} : Cell{y, v});\n      }\n    }\n    cur.pop_back();\n\
    \  };\n  dfs(dfs, t);\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaxCoordinateSteps.hpp
  requiredBy:
  - tests/sequence_grid2_43.cpp
  - tests/sequence_grid2_43_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaxCoordinateSteps.hpp
layout: document
title: "\u5927\u304D\u3044\u65B9\u306E\u5EA7\u6A19\u3092\u7247\u5074\u306B\u8DB3\u3057\
  \u3066\u6307\u5B9A\u70B9\u3078\u79FB\u308B\u6700\u77ED\u624B\u9806\u3092\u6C42\u3081\
  \u308B"
---

非負座標(x,y)に対し、現在のmax(x,y)を一方の座標だけに加える。既知の始点・終点が与えられたとき、最小手数の経路を求める。

## API

`max_coordinate_steps(s,t)`。Cellの行・列を二座標として使う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaxCoordinateSteps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=max_coordinate_steps({1,2},{5,4});assert(p && p->size()==3);
}
~~~
{% endraw %}

## 正当性

終点の大きい成分Xが他方Yの二倍より大きければXを偶数から半分に戻す以外にない。Y＜X＜2YならX−Yに戻す。等号2Yでは両規則の結果が同じ、X=Y>0のときだけ二つの軸上の前駆から選ぶ。軸上では半減のみで再分岐しない。

## 計算量・制約

最大座標 $M$ に対し時間・出力空間 $O(\log(M+2))$。差し戻しで最大座標が半減しないときも、座標和は少なくとも元の1/3減る。
