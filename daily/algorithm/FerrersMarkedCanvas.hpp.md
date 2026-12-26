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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FerrersMarkedCanvas.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FerrersMarkedCanvas.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FerrersMarkedCanvas.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FerrersMarkedCanvas.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FerrersMarkedCanvas.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <functional>\n\
    namespace eez::daily::board {\nstruct FerrersBand{int last_row,width;};\ninline\
    \ std::optional<std::vector<FerrersBand>> ferrers_marked_canvas(int h,int w,const\
    \ std::vector<Cell>& black,const std::vector<Cell>& white){\n    if(h<=0||w<=0)throw\
    \ std::invalid_argument(\"empty\");\n    std::map<int,std::pair<int,int>,std::greater<>>\
    \ marks;\n    auto add=[&](Cell p,bool dark){\n        if(p.r<0||p.r>=h||p.c<0||p.c>=w)throw\
    \ std::invalid_argument(\"cell bounds\");\n        auto& b=marks.try_emplace(p.r,-1,w).first->second;\n\
    \        if(dark)b.first=std::max(b.first,p.c);else b.second=std::min(b.second,p.c);\n\
    \    };\n    for(auto p:black)add(p,true);\n    for(auto p:white)add(p,false);\n\
    \    std::vector<FerrersBand> bands;int end=-1;\n    for(auto [r,b]:marks){if(b.first>end){end=b.first;bands.push_back({r,end+1});}if(b.second<=end)return\
    \ std::nullopt;}\n    std::reverse(bands.begin(),bands.end());return bands;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FerrersMarkedCanvas.hpp
  requiredBy:
  - tests/sequence_grid2_03.cpp
  - tests/sequence_grid2_03_samples.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FerrersMarkedCanvas.hpp
layout: document
title: "\u758E\u306A\u8272\u6307\u5B9A\u3092\u6E80\u305F\u3059\u5DE6\u4E0A\u9589\u5305\
  \u306E\u76E4\u9762\u3092\u4F5C\u308B"
---

黒いセルの左上にある全セルも黒でなければならない。巨大な盤で指定された黒と白を保つ塗り方が存在するか判定し、最小の黒領域を圧縮して返す。

## API

`ferrers_marked_canvas(h,w,black,white)`。結果の各 `{last_row,width}` は、前段の直後からその行（含む）まで左端 width セルを黒とする。最後の段より下は白。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FerrersMarkedCanvas.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=ferrers_marked_canvas(100,100,{{2,7},{8,3}},{{5,4}});
    assert(a&&a->size()==2&&a->back().width==4);
}
~~~
{% endraw %}

## 正当性

各黒指定セルで右下を定める長方形の和集合が、必要な最小の黒集合。下から上へ行を走査し、これまでに見た黒セルの最大列を保つ。同じ行の黒も取り込んだ後、この境界内に白指定があればどの塗り方でも矛盾する。

## 計算量・制約

指定数 $M$ に対し時間 $O(M\log M)$、領域 $O(M)$。縦横は正の int、盤面積分のメモリ不要。
