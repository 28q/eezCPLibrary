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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardKnightArrangements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardKnightArrangements.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ForwardKnightArrangements.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardKnightArrangements.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardKnightArrangements.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ForwardKnightRoutes {\n  int one_two, two_one, count;\n};\ninline\
    \ std::optional<ForwardKnightRoutes> forward_knight_arrangements(int x, int y,\n\
    \                                                                      int cap\
    \ = 2000000) {\n  if (x < 0 || y < 0 || cap < 0) {\n    throw std::invalid_argument(\"\
    knight bounds\");\n  }\n  std::int64_t a = 2LL * y - x, b = 2LL * x - y;\n  if\
    \ (a < 0 || b < 0 || a % 3 || b % 3) {\n    return {};\n  }\n  a /= 3;\n  b /=\
    \ 3;\n  constexpr std::int64_t p = 1000000007;\n  auto n = a + b, k = std::min(a,\
    \ b);\n  if (n > cap || n >= p) {\n    throw std::length_error(\"knight steps\"\
    );\n  }\n  std::int64_t top = 1, bot = 1;\n  for (int i = 1; i <= k; ++i) {\n\
    \    top = top * (n - k + i) % p;\n    bot = bot * i % p;\n  }\n  std::int64_t\
    \ inverse = 1;\n  for (auto e = p - 2; e; e /= 2) {\n    if (e & 1) {\n      inverse\
    \ = inverse * bot % p;\n    }\n    bot = bot * bot % p;\n  }\n  return ForwardKnightRoutes{int(a),\
    \ int(b), int(top * inverse % p)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForwardKnightArrangements.hpp
  requiredBy:
  - tests/sequence_grid2_38.cpp
  - tests/sequence_grid2_38_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForwardKnightArrangements.hpp
layout: document
title: "\u4E8C\u7A2E\u985E\u306E\u524D\u9032\u30CA\u30A4\u30C8\u8DF3\u8E8D\u3060\u3051\
  \u3067\u5230\u9054\u3059\u308B\u7D4C\u8DEF\u6570\u3092\u6C42\u3081\u308B"
---

原点から(1,2)か(2,1)だけで非負格子点(X,Y)へ進む。到達可能性、各跳躍を何回使うか、異なる並べ方の数を求める。

## API

`forward_knight_arrangements(x,y,step_limit=2000000)`。座標は非負32bit。必要歩数が上限または法以上なら例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ForwardKnightArrangements.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=forward_knight_arrangements(3,3); assert(v && v->one_two==1 && v->count==2);
}
~~~
{% endraw %}

## 正当性

(1,2)をa回、(2,1)をb回とすると a+2b=X、2a+b=Y。したがってa=(2Y−X)/3、b=(2X−Y)/3が非負整数であることが必要十分。順序の制限が他にないため経路数は二項係数。

## 計算量・制約

時間 $O(\min(a,b)+\log p)$、空間 $O(1)$（固定素数 $p=1000000007$）。
