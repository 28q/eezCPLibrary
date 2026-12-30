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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TetrominoHardDrop.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TetrominoHardDrop.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TetrominoHardDrop.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TetrominoHardDrop.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\nnamespace eez::daily::board\
    \ {\nstruct TetrominoPlacement{int quarter_turns,top,left;std::vector<int> cleared_rows;};\n\
    // Spawn at top already oriented, drop straight until blocked, then remove all\
    \ full rows.\ninline std::vector<TetrominoPlacement> tetromino_hard_drops(const\
    \ Bits& p,const Bits& q,char kind){\n    auto [h,w]=detail::bits(p);if(detail::bits(q)!=detail::Shape{h,w})return\
    \ {};\n    std::array<Cell,4> cells{};\n    switch(kind){\n    case 'I':cells={Cell{0,0},{0,1},{0,2},{0,3}};break;\n\
    \    case 'O':cells={Cell{0,0},{0,1},{1,0},{1,1}};break;\n    case 'T':cells={Cell{0,0},{0,1},{0,2},{1,1}};break;\n\
    \    case 'L':cells={Cell{0,0},{1,0},{2,0},{2,1}};break;\n    case 'J':cells={Cell{0,1},{1,1},{2,1},{2,0}};break;\n\
    \    case 'S':cells={Cell{0,1},{0,2},{1,0},{1,1}};break;\n    case 'Z':cells={Cell{0,0},{0,1},{1,1},{1,2}};break;\n\
    \    default:throw std::invalid_argument(\"unknown tetromino\");}\n    if(!h||!w)return\
    \ {};\n    for(auto const& row:p)if(row.find('0')==std::string::npos)throw std::invalid_argument(\"\
    source already contains full line\");\n    std::vector<TetrominoPlacement> out;std::vector<unsigned>\
    \ seen;\n    for(int rot=0;rot<4;++rot){\n        unsigned signature=0;int height=0,width=0;for(auto\
    \ c:cells){signature|=1U<<(c.r*4+c.c);height=std::max(height,c.r+1);width=std::max(width,c.c+1);}\n\
    \        if(std::find(seen.begin(),seen.end(),signature)==seen.end()&&height<=h&&width<=w){seen.push_back(signature);\n\
    \            for(int l=0;l<=w-width;++l){auto fit=[&](int t){if(t>h-height)return\
    \ false;for(auto c:cells)if(p[t+c.r][l+c.c]=='1')return false;return true;};\n\
    \                if(!fit(0))continue;\n                int t=0;while(t<h-height&&fit(t+1))++t;Bits\
    \ v=p;for(auto c:cells)v[t+c.r][l+c.c]='1';\n                std::vector<int>\
    \ full;int dest=h-1;for(int i=h-1;i>=0;--i){if(v[i].find('0')==std::string::npos)full.push_back(i);else{if(i!=dest)v[dest]=v[i];--dest;}}\n\
    \                for(int i=0;i<=dest;++i)v[i]=std::string(w,'0');\n          \
    \      if(v==q){std::reverse(full.begin(),full.end());out.push_back({rot,t,l,std::move(full)});}\n\
    \            }}\n        for(auto& c:cells)c={c.c,height-1-c.r};\n    }\n    return\
    \ out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TetrominoHardDrop.hpp
  requiredBy:
  - tests/sequence_grid_03.cpp
  timestamp: '2026-12-25 01:57:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TetrominoHardDrop.hpp
layout: document
title: "\u30C6\u30C8\u30ED\u30DF\u30CE\u843D\u4E0B\u30FB\u5B8C\u6210\u884C\u524A\u9664\
  \u306B\u3088\u308B\u4E8C\u5024\u76E4\u5909\u63DB\u306E\u9006\u7B97"
---

固定済み二値盤面とテトロミノ一個に対し、向きと列を決めて真下に落とす。一度に完成行をすべて消した結果が目標盤面になる全配置を求める。

## API

`tetromino_hard_drops(p,q,kind)`（名前空間 `eez::daily::board`）

`kind` は `I,O,T,L,J,S,Z`。`quarter_turns,top,left`（時計回りの回転数と着地時の外接矩形左上）、`cleared_rows`（削除前の行番号）を返す。出現時は最上段から図形全体が盤内。途中の横移動・回転・隠し行はない。元盤面に既に完成行があれば不正。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TetrominoHardDrop.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=tetromino_hard_drops({"0000"},{"0000"},'I');
    assert(p.size()==1 && p[0].cleared_rows.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

各正規化形を時計回りに回し、相異なる向きごとに置ける開始列を列挙する。最上段から重ならずに連続して下げられる最後の高さのみが着地点。固定した後は全完成行を同時に消し、残る行の順序を保って下詰めする。初期形は I が水平、T は上段三個・中央の真下に一個、L は左に縦三個と右下、J は左右反転、S は上段右二個、Z は上段左二個。

## 計算量と契約

各配置で再構成・目標照合するため時間 $O(HW^2)$、出力を除く空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
