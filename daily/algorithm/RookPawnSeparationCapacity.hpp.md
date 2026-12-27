---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_38.cpp
    title: tests/sequence_grid2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_38_samples.cpp
    title: tests/sequence_grid2_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RookPawnSeparationCapacity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookPawnSeparationCapacity.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RookPawnSeparationCapacity.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RookPawnSeparationCapacity.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookPawnSeparationCapacity.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::int64_t> rook_pawn_capacity(int n, int rooks) {\n\
    \  if (n < 0 || rooks < 0) {\n    throw std::invalid_argument(\"piece counts\"\
    );\n  }\n  if (rooks > n) {\n    return {};\n  }\n  int free = n - rooks;\n  return\
    \ std::int64_t(free) * std::min(free, n / 2 + n % 2);\n}\nstruct RookPawnLayout\
    \ {\n  std::vector<Cell> rooks, pawns;\n};\ninline std::optional<RookPawnLayout>\
    \ rook_pawn_layout(int n, int a, std::int64_t b,\n                           \
    \                           std::size_t cap = 200000) {\n  auto v = rook_pawn_capacity(n,\
    \ a);\n  if (b < 0) {\n    throw std::invalid_argument(\"pawn count\");\n  }\n\
    \  if (!v || b > *v) {\n    return {};\n  }\n  if (std::uint64_t(a) + std::uint64_t(b)\
    \ > cap) {\n    throw std::length_error(\"piece output\");\n  }\n  int f = n -\
    \ a, p = std::min(f, n / 2 + n % 2);\n  RookPawnLayout out;\n  for (int r = 0;\
    \ int(out.rooks.size()) < a; ++r) {\n    if (r % 2 == 0 && r / 2 < p) {\n    \
    \  continue;\n    }\n    out.rooks.push_back({r, int(out.rooks.size())});\n  }\n\
    \  for (int c = a; c < n && b; ++c) {\n    for (int j = 0; j < p && b; ++j) {\n\
    \      out.pawns.push_back({2 * j, c});\n      --b;\n    }\n  }\n  return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RookPawnSeparationCapacity.hpp
  requiredBy:
  - tests/sequence_grid2_38_samples.cpp
  - tests/sequence_grid2_38.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RookPawnSeparationCapacity.hpp
layout: document
title: "\u4E92\u3044\u3092\u653B\u6483\u3057\u306A\u3044\u30EB\u30FC\u30AF\u3068\u4E0A\
  \u5411\u304D\u6B69\u5175\u306E\u914D\u7F6E\u5BB9\u91CF\u3092\u6C42\u3081\u308B"
---

N×N盤にA個のルークを置く。ルークの行・列に他の駒を置けず、歩兵の真上に駒を置けない。共存できる歩兵数の最大と、希望個数の具体配置を求める。

## API

`rook_pawn_capacity(n,rooks)`、`rook_pawn_layout(n,rooks,pawns,output_limit=200000)`。配置不能は nullopt、復元出力上限は例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RookPawnSeparationCapacity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(rook_pawn_capacity(5,2)==9); auto z=rook_pawn_layout(5,2,4); assert(z && z->pawns.size()==4);
}
~~~
{% endraw %}

## 正当性

A個のルークは相異なるA行・A列を占め、残る各列の歩兵数は空き行N−Aと、連続行を使えないための上限⌈N/2⌉の小さい方。0,2,4,...の行を可能なだけルークなしに残せば、すべての空き列でこの上限を同時に達成できる。

## 計算量・制約

容量時間・空間 $O(1)$、復元時間 $O(N+A+B)$、空間 $O(N+A+B)$（歩兵 $B$ 個）。
