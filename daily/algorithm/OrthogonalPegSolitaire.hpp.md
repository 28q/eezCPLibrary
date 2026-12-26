---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_18.cpp
    title: tests/sequence_grid2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_18_samples.cpp
    title: tests/sequence_grid2_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrthogonalPegSolitaire.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthogonalPegSolitaire.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrthogonalPegSolitaire.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrthogonalPegSolitaire.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthogonalPegSolitaire.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_set>\n\
    namespace eez::daily::board {\ninline std::pair<int, int> orthogonal_peg_solitaire(const\
    \ Bits &a) {\n  auto [h, w] = detail::shape(a);\n  if (h * w > 64) {\n    throw\
    \ std::length_error(\"peg board\");\n  }\n  using U = std::uint64_t;\n  U init\
    \ = 0;\n  std::vector<std::pair<U, U>> tri;\n  for (int i = 0; i < h * w; ++i)\
    \ {\n    char x = a[i / w][i % w];\n    if (x == '#') {\n      continue;\n   \
    \ }\n    if (x == 'o') {\n      init |= U(1) << i;\n    } else if (x != '.') {\n\
    \      throw std::invalid_argument(\"peg cell\");\n    }\n    for (int k = 0;\
    \ k < 4; ++k) {\n      int r = i / w + 2 * detail::dr[k], c = i % w + 2 * detail::dc[k];\n\
    \      if (r < 0 || r >= h || c < 0 || c >= w || a[r][c] == '#') {\n        continue;\n\
    \      }\n      int j = r * w + c, m = (i + j) / 2;\n      if (a[m / w][m % w]\
    \ == '#') {\n        continue;\n      }\n      U two = (U(1) << i) | (U(1) <<\
    \ m);\n      tri.emplace_back(two, two | (U(1) << j));\n    }\n  }\n  int n =\
    \ std::popcount(init), best = n;\n  if (n > 12) {\n    throw std::length_error(\"\
    peg count\");\n  }\n  std::unordered_set<U> seen;\n  auto dfs = [&](auto &&self,\
    \ U b) -> void {\n    if (!seen.insert(b).second) {\n      return;\n    }\n  \
    \  best = std::min(best, std::popcount(b));\n    for (auto [two, all] : tri) {\n\
    \      if ((b & all) == two) {\n        self(self, b ^ all);\n      }\n    }\n\
    \  };\n  dfs(dfs, init);\n  return {best, n - best};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrthogonalPegSolitaire.hpp
  requiredBy:
  - tests/sequence_grid2_18_samples.cpp
  - tests/sequence_grid2_18.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrthogonalPegSolitaire.hpp
layout: document
title: "\u96A3\u306E\u30D4\u30F3\u3092\u98DB\u3073\u8D8A\u3048\u3066\u6D88\u3059\u6700\
  \u5C11\u6B8B\u6570"
---

穴・ピン・使用不能マスがある小盤で、ピンで隣のピンを飛び越えてその先の空き穴に入り、飛び越えたピンを消す。最少の残数とその手数を求める。

## API

`orthogonal_peg_solitaire(board)`。64マス以内・ピン12本以下、# は使用不能、. は空き穴、o はピン。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrthogonalPegSolitaire.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [left,moves]=orthogonal_peg_solitaire({"oo."}); assert(left==1 && moves==1);
}
~~~
{% endraw %}

## 正当性

合法な三つ組ごとに2ピンと空穴の占有マスクを固定する。その三つ組の占有を反転して辿れる全状態を調べる。1手で必ず1本減るため最適な手数も初期本数との差で決まる。

## 計算量・制約

$S=HW$、訪問状態数を $V$ とすると、平均時間 $O(SV)$、空間 $O(S+V)$。探索は指数的になり得る。
