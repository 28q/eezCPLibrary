---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_17.cpp
    title: tests/sequence_grid2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_17_samples.cpp
    title: tests/sequence_grid2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CarvedCubeLines.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarvedCubeLines.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CarvedCubeLines.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CarvedCubeLines.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarvedCubeLines.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include <set>\nnamespace eez::daily::board {\nclass CarvedCubeLines {\n  int\
    \ n;\n  std::set<std::array<int, 3>> gone;\n  std::array<std::map<std::pair<int,\
    \ int>, int>, 3> counts;\n  std::int64_t holes = 0;\n\npublic:\n  explicit CarvedCubeLines(int\
    \ size) : n(size) {\n    if (n < 2) {\n      throw std::invalid_argument(\"side\
    \ < 2\");\n    }\n  }\n  std::int64_t erase(int x, int y, int z) {\n    std::array\
    \ p{x, y, z};\n    for (int a : p) {\n      if (a < 0 || a >= n) {\n        throw\
    \ std::out_of_range(\"voxel\");\n      }\n    }\n    if (gone.insert(p).second)\
    \ {\n      for (int i = 0; i < 3; ++i) {\n        if (++counts[i][{p[(i + 1) %\
    \ 3], p[(i + 2) % 3]}] == n) {\n          ++holes;\n        }\n      }\n    }\n\
    \    return holes;\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CarvedCubeLines.hpp
  requiredBy:
  - tests/sequence_grid2_17.cpp
  - tests/sequence_grid2_17_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CarvedCubeLines.hpp
layout: document
title: "\u4E09\u6B21\u5143\u683C\u5B50\u306E\u70B9\u524A\u9664\u3068\u8EF8\u5E73\u884C\
  \u306E\u5168\u9577\u76F4\u7DDA\u306E\u500B\u6570"
---

一辺 N の立方体から単位立方体を順に取り除く。各手の後、長さ N の直線状の棒を入れられる軸平行の位置の数を求める。

## API

`CarvedCubeLines(n)`、`erase(x,y,z)`。N は2以上。既に空のマスを消しても状態は変わらない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CarvedCubeLines.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    CarvedCubeLines b(2); assert(b.erase(0,0,0)==0 && b.erase(1,0,0)==1);
}
~~~
{% endraw %}

## 正当性

消去点を含む各軸の直線は1本ずつ。その累積消去数が初めて N となるときだけ答えを増やす。

## 計算量・制約

$Q$ 回の削除で時間 $O(Q\log Q)$、空間 $O(Q)$。
