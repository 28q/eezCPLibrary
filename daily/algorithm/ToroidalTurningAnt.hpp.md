---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_03.cpp
    title: tests/sequence_grid2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_03_samples.cpp
    title: tests/sequence_grid2_03_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ToroidalTurningAnt.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToroidalTurningAnt.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ToroidalTurningAnt.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ToroidalTurningAnt.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToroidalTurningAnt.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct TurningAntState{Bits board;Cell position;int direction;};\ninline\
    \ TurningAntState toroidal_turning_ant(Bits g,Cell p,int d,std::uint64_t steps){\n\
    \    auto [h,w]=detail::bits(g);if(p.r<0||p.r>=h||p.c<0||p.c>=w||d<0||d>=4)throw\
    \ std::invalid_argument(\"ant\");\n    for(std::uint64_t i=0;i<steps;++i){char&\
    \ b=g[p.r][p.c];d=(d+(b=='0'?1:3))%4;b=b=='0'?'1':'0';p.r+=detail::dr[d];p.c+=detail::dc[d];\n\
    \        if(p.r<0)p.r=h-1;else if(p.r==h)p.r=0;\n        if(p.c<0)p.c=w-1;else\
    \ if(p.c==w)p.c=0;}\n    return {std::move(g),p,d};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ToroidalTurningAnt.hpp
  requiredBy:
  - tests/sequence_grid2_03.cpp
  - tests/sequence_grid2_03_samples.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ToroidalTurningAnt.hpp
layout: document
title: "\u30C8\u30FC\u30E9\u30B9\u4E8C\u5024\u683C\u5B50\u306E\u53CD\u8EE2\u30FB\u5024\
  \u306B\u5FDC\u3058\u305F\u65CB\u56DE\u30FB\u79FB\u52D5\u306E\u53CD\u5FA9\uFF08Langton\
  \ \u306E\u30A2\u30EA\uFF09"
---

二値盤の指定位置・向きから始め、白なら右折、黒なら左折し、そのセルを反転して一歩進む。端から反対側へ回るとき、指定手数後の盤・位置・向きを求める。

## API

`toroidal_turning_ant(g,start,direction,steps)`。盤は `0` が白、`1` が黒。向きは0,1,2,3が上,右,下,左。steps は uint64_t、時間は手数に比例。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ToroidalTurningAnt.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=toroidal_turning_ant({"00"},{0,0},0,1);
    assert((a.board==Bits{"10"}&&a.position==Cell{0,1}&&a.direction==1));
}
~~~
{% endraw %}

## 正当性

各手で読むのは移動前のセルのみなので、反転前のビットで回転方向を選び、反転後に一歩進む直接シミュレーションと定義が一致する。座標ごとに端の一歩だけを折り返す。

## 計算量・制約

時間 $O(HW+T)$、領域 $O(HW)$（返す盤込み）。周期短縮は仮定しない。
