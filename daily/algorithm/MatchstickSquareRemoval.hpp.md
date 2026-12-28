---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_44.cpp
    title: tests/sequence_grid2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_44_samples.cpp
    title: tests/sequence_grid2_44_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MatchstickSquareRemoval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchstickSquareRemoval.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MatchstickSquareRemoval.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MatchstickSquareRemoval.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchstickSquareRemoval.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<int> matchstick_square_removal(int n, const std::vector<int>\
    \ &missing) {\n  if (n < 1 || n > 5) {\n    throw std::invalid_argument(\"1..5\"\
    );\n  }\n  using U = std::uint64_t;\n  int e = 2 * n * (n + 1), stride = 2 * n\
    \ + 1;\n  U avail = (U(1) << e) - 1;\n  for (int v : missing) {\n    if (v < 0\
    \ || v >= e) {\n      throw std::out_of_range(\"edge\");\n    }\n    avail &=\
    \ ~(U(1) << v);\n  }\n  std::vector<U> sq;\n  for (int k = 1; k <= n; ++k) {\n\
    \    for (int r = 0; r + k <= n; ++r) {\n      for (int c = 0; c + k <= n; ++c)\
    \ {\n        U m = 0;\n        for (int t = 0; t < k; ++t) {\n          for (int\
    \ v : {r * stride + c + t, (r + k) * stride + c + t, (r + t) * stride + n + c,\n\
    \                        (r + t) * stride + n + c + k}) {\n            m |= U(1)\
    \ << v;\n          }\n        }\n        sq.push_back(m);\n      }\n    }\n  }\n\
    \  std::vector<int> path;\n  auto dfs = [&](auto &&self, U left, int d) -> bool\
    \ {\n    U used = 0, cand = 0;\n    int lower = 0;\n    for (U s : sq) {\n   \
    \   if ((s & left) == s) {\n        if (!cand) {\n          cand = s;\n      \
    \  }\n        if (!(s & used)) {\n          used |= s;\n          ++lower;\n \
    \       }\n      }\n    }\n    if (!cand) {\n      return true;\n    }\n    if\
    \ (lower > d) {\n      return false;\n    }\n    while (cand) {\n      int i =\
    \ std::countr_zero(cand);\n      cand &= cand - 1;\n      path.push_back(i);\n\
    \      if (self(self, left ^ (U(1) << i), d - 1)) {\n        return true;\n  \
    \    }\n      path.pop_back();\n    }\n    return false;\n  };\n  for (int d =\
    \ 0; !dfs(dfs, avail, d); ++d) {\n  }\n  return path;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MatchstickSquareRemoval.hpp
  requiredBy:
  - tests/sequence_grid2_44.cpp
  - tests/sequence_grid2_44_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MatchstickSquareRemoval.hpp
layout: document
title: "\u5168\u3066\u306E\u8EF8\u5E73\u884C\u6B63\u65B9\u5F62\u3092\u58CA\u3059\u6700\
  \u5C11\u306E\u30DE\u30C3\u30C1\u68D2\u9664\u53BB\u3092\u6C42\u3081\u308B"
---

N×Nセルの格子辺の一部が欠けている。残るどの大きさの正方形の周にも少なくとも一本の欠損を作るため、追加で抜く棒を最少化する。

## API

`matchstick_square_removal(n,missing)`。1..5。0始まりの辺番号は行ごとに水平N本・縦N+1本を交互に並べ、最後は水平N本。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MatchstickSquareRemoval.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(matchstick_square_removal(1,{}).size()==1);
}
~~~
{% endraw %}

## 正当性

残る任意の正方形は最適解でもいずれかの周辺を失うので、その四辺上の単位棒全てに分岐する。辺を共有しない未破壊正方形数は追加除去の下界。深さを増やす探索が最小解を返す。

## 計算量・制約

辺数 $E=2N(N+1)$、正方形数 $S=O(N^3)$、最適手数 $D$。探索時間 $O((4N)^D S)$、補助空間 $O(E+S+D)$。
