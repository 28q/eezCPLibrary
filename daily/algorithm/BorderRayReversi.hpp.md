---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BorderRayReversi.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BorderRayReversi.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BorderRayReversi.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BorderRayReversi.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BorderRayReversi.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass BorderRayReversi {\n  int n;\n  std::size_t s = 1;\n  std::vector<int>\
    \ col, row;\n  std::int64_t count;\n  int query(const std::vector<int> &t, int\
    \ i) const {\n    int v = n - 1;\n    for (std::size_t k = s + i; k; k /= 2) {\n\
    \      v = std::min(v, t[k]);\n    }\n    return v;\n  }\n  void cap(std::vector<int>\
    \ &t, int lo, int hi, int val) {\n    for (std::size_t l = s + lo, r = s + hi;\
    \ l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n        t[l] = std::min(t[l],\
    \ val);\n        ++l;\n      }\n      if (r & 1) {\n        --r;\n        t[r]\
    \ = std::min(t[r], val);\n      }\n    }\n  }\n  std::int64_t apply(std::vector<int>\
    \ &a, std::vector<int> &b, int x) {\n    if (x < 1 || x >= n - 1) {\n      throw\
    \ std::out_of_range(\"interior line\");\n    }\n    int stop = query(a, x);\n\
    \    count -= stop - 1;\n    cap(a, x, x + 1, 1);\n    cap(b, 1, stop, x);\n \
    \   return count;\n  }\n\npublic:\n  explicit BorderRayReversi(int side) : n(side),\
    \ count(0) {\n    if (n < 3 || n > 10000000) {\n      throw std::invalid_argument(\"\
    side\");\n    }\n    while (s < std::size_t(n)) {\n      s *= 2;\n    }\n    col.assign(2\
    \ * s, n - 1);\n    row = col;\n    count = std::int64_t(n - 2) * (n - 2);\n \
    \ }\n  std::int64_t down(int c) { return apply(col, row, c); }\n  std::int64_t\
    \ right(int r) { return apply(row, col, r); }\n  std::int64_t remaining() const\
    \ { return count; }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BorderRayReversi.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BorderRayReversi.hpp
layout: document
title: "\u4E0A\u7AEF\u30FB\u5DE6\u7AEF\u304B\u3089\u6700\u521D\u306E\u767D\u30BB\u30EB\
  \u307E\u3067\u306E\u4E8C\u5024\u30BB\u30EB\u4E00\u62EC\u5909\u66F4\u3068\u6B8B\u5B58\
  \u500B\u6570"
---

正方盤の内側を黒、右辺・下辺を白にして開始する。上辺から下へ、または左辺から右へ最初の白石まで黒石を白くする操作を繰り返し、残る黒石数を求める。

## API

`BorderRayReversi(n)`、`down(column)`、`right(row)`、`remaining()`。引数は0始まりの内側の行列番号。重複操作も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BorderRayReversi.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    BorderRayReversi b(5); assert(b.down(2)==6 && b.right(2)==5 && b.down(2)==5);
}
~~~
{% endraw %}

## 正当性

各行の最左の白石と各列の最上の白石を管理する。白化した線分は、反対軸の接頭区間に対する上限更新になる。区間の上限を線分木に保持し、1点の実値は葉までの最小で得る。

## 計算量・制約

構築・空間 $O(N)$、更新 $O(\log N)$、個数取得 $O(1)$。
