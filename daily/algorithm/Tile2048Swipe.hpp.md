---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_03.cpp
    title: tests/sequence_grid_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/Tile2048Swipe.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/Tile2048Swipe.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/Tile2048Swipe.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/Tile2048Swipe.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nusing\
    \ Tile2048Board=std::vector<std::vector<std::uint64_t>>;\nstruct Swipe2048Result{Tile2048Board\
    \ board;bool changed;std::optional<std::uint64_t> score;};\n// Exactly one ordinary\
    \ move, without a random spawn. Rows/columns read from the destination edge.\n\
    inline Swipe2048Result tile_2048_swipe(const Tile2048Board& p,char direction){\n\
    \    auto [h,w]=detail::shape(p);if(direction!='L'&&direction!='R'&&direction!='U'&&direction!='D')throw\
    \ std::invalid_argument(\"invalid direction\");\n    const bool hor=direction=='L'||direction=='R',rev=direction=='R'||direction=='D';auto\
    \ q=p;\n    std::optional<std::uint64_t> score=0;auto val=[&](int k,int j)->std::uint64_t&{if(rev)j=(hor?w:h)-1-j;return\
    \ hor?q[k][j]:q[j][k];};\n    for(int k=0;k<(hor?h:w);++k){int n=hor?w:h;std::vector<std::uint64_t>\
    \ v;for(int i=0;i<n;++i){auto x=val(k,i);if(x&&!std::has_single_bit(x))throw std::invalid_argument(\"\
    tile is not a power of two\");if(x)v.push_back(x);val(k,i)=0;}\n        int j=0;for(std::size_t\
    \ i=0;i<v.size();++i){auto x=v[i];if(i+1<v.size()&&v[i+1]==x){if(x>UINT64_MAX/2)throw\
    \ std::overflow_error(\"merged tile exceeds uint64_t\");x*=2;++i;if(score){if(*score>UINT64_MAX-x)score.reset();else\
    \ *score+=x;}}val(k,j++)=x;}}\n    bool changed=q!=p;return {std::move(q),changed,score};\n\
    }\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/Tile2048Swipe.hpp
  requiredBy:
  - tests/sequence_grid_03.cpp
  timestamp: '2026-12-25 01:57:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/Tile2048Swipe.hpp
layout: document
title: "\u4E8C\u5024\u51AA\u5024\u306E\u5217\u5727\u7E2E\u30FB\u7B49\u5024\u4F75\u5408\
  \u306B\u3088\u308B\u884C\u5217\u4E00\u65B9\u5411\u66F4\u65B0\uFF082048\uFF09"
---

空マスまたは二の冪のタイルからなる盤面に対し、上下左右の一方向へのスワイプで得られる盤面と得点を求める。ランダムなタイルの出現は含めない。

## API

`tile_2048_swipe(p,direction)`（名前空間 `eez::daily::board`）

`Tile2048Board` は `vector<vector<uint64_t>>`、`0` が空き。方向は `U,R,D,L`。`Swipe2048Result` の `board,changed,score` が次盤面・変化の有無・合体得点。合体後の値が表現不能なら `overflow_error`、得点合計だけのあふれは `score=nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/Tile2048Swipe.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=tile_2048_swipe({{2,2,4,0}},'L');
    assert(p.board[0][0]==4 && p.board[0][1]==4 && p.score==4);
}
~~~
{% endraw %}

## 判定の根拠

各線で進行方向の端から非零タイルを並べる。先頭二つが等しければ合体させて両方消費し、異なれば先頭のみを確定する。この順に確定済みのタイルを再比較しなければ一手中の二重合体は起こらない。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
