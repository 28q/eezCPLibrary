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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BijectiveTorusBelts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BijectiveTorusBelts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BijectiveTorusBelts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BijectiveTorusBelts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BijectiveTorusBelts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline unsigned bijective_torus_belts(const Bits &a, unsigned mod) {\n  auto\
    \ [h, w] = detail::shape(a);\n  if (!mod) {\n    throw std::invalid_argument(\"\
    zero modulus\");\n  }\n  int n = h * w;\n  std::vector<int> p(n, -1), edges(n);\n\
    \  auto root = [&](int i) {\n    int r = i;\n    while (p[r] >= 0) {\n      r\
    \ = p[r];\n    }\n    while (i != r) {\n      int q = p[i];\n      p[i] = r;\n\
    \      i = q;\n    }\n    return r;\n  };\n  for (int i = 0; i < n; ++i) {\n \
    \   int r = i / w, c = i % w, dy = 0, dx = 0;\n    switch (a[r][c]) {\n    case\
    \ '|':\n      dy = 1;\n      break;\n    case '-':\n      dx = 1;\n      break;\n\
    \    case '/':\n      dy = 1;\n      dx = -1;\n      break;\n    case '\\\\':\n\
    \      dy = dx = 1;\n      break;\n    default:\n      throw std::invalid_argument(\"\
    belt\");\n    }\n    auto wrap = [](int x, int z) { return x < 0 ? z - 1 : x ==\
    \ z ? 0 : x; };\n    int u = root(wrap(r + dy, h) * w + wrap(c + dx, w)),\n  \
    \      v = root(wrap(r - dy, h) * w + wrap(c - dx, w));\n    if (u != v) {\n \
    \     if (p[u] > p[v]) {\n        std::swap(u, v);\n      }\n      p[u] += p[v];\n\
    \      p[v] = u;\n      edges[u] += edges[v];\n    }\n    ++edges[u];\n  }\n \
    \ std::uint64_t ans = 1 % mod;\n  for (int i = 0; i < n; ++i) {\n    if (p[i]\
    \ < 0) {\n      if (edges[i] != -p[i]) {\n        return 0;\n      }\n      ans\
    \ = ans * 2 % mod;\n    }\n  }\n  return unsigned(ans);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BijectiveTorusBelts.hpp
  requiredBy:
  - tests/sequence_grid2_31_samples.cpp
  - tests/sequence_grid2_31.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BijectiveTorusBelts.hpp
layout: document
title: "\u5404\u30D9\u30EB\u30C8\u306E\u5411\u304D\u3092\u9078\u3073\u3001\u30C8\u30FC\
  \u30E9\u30B9\u76E4\u306E\u4E00\u6589\u79FB\u52D5\u3092\u5168\u5358\u5C04\u306B\u3059\
  \u308B"
---

各マスに縦・横・二種類の対角ベルトがあり、向きは両端のいずれかに選べる。トーラス上で全マスの駒を同時に1歩動かしても衝突しない向き付けの数を求める。

## API

`bijective_torus_belts(board,mod)`。記号は縦棒、ハイフン、左右の斜線。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BijectiveTorusBelts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(bijective_torus_belts({"---","---","---"},1000003)==8);
}
~~~
{% endraw %}

## 正当性

各出発点を二つの着地点を結ぶ無向辺とみなす。全頂点にちょうど1本を向けるには各連結成分が辺数＝頂点数でなければならない。この条件では成分は単閉路に木を付けた形。葉の向きは強制され、閉路だけが二択。多重辺・自己ループでも物理的な二方向の数は同じ。

## 計算量・制約

時間 $O(HW\,\alpha(HW))$、空間 $O(HW)$。
