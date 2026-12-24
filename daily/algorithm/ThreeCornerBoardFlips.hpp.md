---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_02.cpp
    title: tests/sequence_grid_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCornerBoardFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCornerBoardFlips.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCornerBoardFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCornerBoardFlips.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\nnamespace eez::daily::board\
    \ {\nusing TripleFlip=std::array<Cell,3>;\n// A move toggles exactly three distinct\
    \ cells in one adjacent 2x2 square.\ninline std::optional<std::vector<TripleFlip>>\
    \ three_corner_board_flips(const Bits& p,const Bits& q){\n    auto [h,w]=detail::bits(p);if(detail::bits(q)!=detail::Shape{h,w})return\
    \ {};\n    std::vector<TripleFlip> out;if(h<2||w<2)return p==q?std::optional(out):std::nullopt;\n\
    \    Bits d=p;for(int i=0;i<h;++i)for(int j=0;j<w;++j)d[i][j]=char(p[i][j]!=q[i][j]);\n\
    \    auto flip=[&](Cell x,Cell y,Cell z){out.push_back({x,y,z});for(auto c:out.back())d[c.r][c.c]^=1;};\n\
    \    for(int i=0;i<h-2;++i)for(int j=0;j<w;++j)if(d[i][j])flip({i,j},{i+1,j},{i+1,j+1<w?j+1:j-1});\n\
    \    int i=h-2;for(int j=0;j<w-2;++j){int a=d[i][j],b=d[i+1][j];if(a&&b)flip({i,j},{i+1,j},{i,j+1});\n\
    \        else if(a||b)flip({a?i:i+1,j},{i,j+1},{i+1,j+1});}\n    for(;;){std::vector<Cell>\
    \ one,zero;for(int r=h-2;r<h;++r)for(int c=w-2;c<w;++c)(d[r][c]?one:zero).push_back({r,c});\n\
    \        if(one.empty())break;\n        if(one.size()>=3)flip(one[0],one[1],one[2]);else\
    \ flip(one[0],zero[0],zero[1]);}\n    return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeCornerBoardFlips.hpp
  requiredBy:
  - tests/sequence_grid_02.cpp
  timestamp: '2026-12-25 01:52:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeCornerBoardFlips.hpp
layout: document
title: "2\xD72 \u306E\u56DB\u9685\u306E\u3046\u3061\u4E09\u3064\u3092\u53CD\u8EE2\u3059\
  \u308B"
---

二値盤面 $P,Q$ に対し、隣接する $2\times2$ 正方形の四セルのうち、異なる三セルを同時に反転して $P$ を $Q$ にする。

## API

`three_corner_board_flips(p,q)`（名前空間 `eez::daily::board`）

`optional<vector<TripleFlip>>`。各要素が三つのセル。不能なら `nullopt`。最短性は保証しない。二行二列以上では必ず可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeCornerBoardFlips.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto s=three_corner_board_flips({"00","00"},{"11","10"});
    assert(s && s->size()==1);
}
~~~
{% endraw %}

## 判定の根拠

上から最終二行まで、一つの不一致を次行の二セルとともに反転して確定する。残り二行は左から最終二列まで確定できる。最後の正方形で不一致数が $3,4$ なら三つの不一致を反転し、$1,2$ なら不一致一つと一致二つを反転する。$4\to1\to2\to3\to0$ の中の経路で終了する。

## 計算量と契約

時間・空間 $O(HW)$。最終ブロックは高々四手。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
