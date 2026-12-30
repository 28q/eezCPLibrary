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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSheetOverlay.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSheetOverlay.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSheetOverlay.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSheetOverlay.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ SheetOverlay {Cell first_offset,second_offset;};\n// Translate each binary shape\
    \ once. Filled cells may overlap, but may not lie outside the target.\ninline\
    \ std::optional<SheetOverlay> two_sheet_overlay(const Bits& a,const Bits& b,const\
    \ Bits& q){\n    auto [h,w]=detail::bits(q);detail::bits(a);detail::bits(b);\n\
    \    auto cells=[](const Bits& g){std::vector<Cell> v;for(int i=0;i<static_cast<int>(g.size());++i)for(int\
    \ j=0;j<static_cast<int>(g[i].size());++j)if(g[i][j]=='1')v.push_back({i,j});return\
    \ v;};\n    auto A=cells(a),B=cells(b),Q=cells(q);\n    auto placements=[&](const\
    \ std::vector<Cell>& s){std::vector<Cell> offsets;if(s.empty()){offsets.push_back({0,0});return\
    \ offsets;}\n        for(auto anchor:Q){Cell d{anchor.r-s[0].r,anchor.c-s[0].c};bool\
    \ ok=true;for(auto x:s){\n            const auto i=std::int64_t(x.r)+d.r,j=std::int64_t(x.c)+d.c;if(i<0||i>=h||j<0||j>=w||q[i][j]!='1'){ok=false;break;}}\n\
    \            if(ok)offsets.push_back(d);}\n        return offsets;};\n    auto\
    \ va=placements(A),vb=placements(B);if(va.empty()||vb.empty())return {};\n   \
    \ std::vector<char> marked(h*w);\n    for(auto u:va){for(auto x:A)marked[(x.r+u.r)*w+(x.c+u.c)]=1;\n\
    \        for(auto v:vb){std::size_t count=A.size();for(auto x:B)if(!marked[(x.r+v.r)*w+(x.c+v.c)])++count;if(count==Q.size())return\
    \ SheetOverlay{u,v};}\n        for(auto x:A)marked[(x.r+u.r)*w+(x.c+u.c)]=0;}\n\
    \    return {};\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoSheetOverlay.hpp
  requiredBy:
  - tests/sequence_grid_03.cpp
  timestamp: '2026-12-25 01:57:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoSheetOverlay.hpp
layout: document
title: "\u4E8C\u3064\u306E\u4E8C\u5024\u884C\u5217\u306E\u5E73\u884C\u79FB\u52D5\u30FB\
  \u8AD6\u7406\u548C\u306B\u3088\u308B\u76EE\u6A19\u884C\u5217\u306E\u69CB\u6210"
---

二枚の二値シートと目標盤面に対し、それぞれのシートを一度ずつ平行移動し、1 の和集合が目標の 1 に厳密に一致する配置を求める。回転・切り取りは不可。

## API

`two_sheet_overlay(a,b,q)`（名前空間 `eez::daily::board`）

`optional<SheetOverlay>`。`first_offset,second_offset` を元の各セル座標に加える。0 の余白は盤外にはみ出してよいが 1 はすべて盤内。空シートの平行移動は代表 `{0,0}`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoSheetOverlay.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=two_sheet_overlay({"11"},{"1"},{"111"});
    assert(p.has_value());
}
~~~
{% endraw %}

## 判定の根拠

各シートから一つの 1 を固定すると、その移動先は目標の 1 のどれか。よって全候補を列挙し、シートの全 1 が目標内に収まるものだけを残せる。二つの合法候補を重ねた相異なる 1 の個数が目標の個数に等しければ被覆が完全。

## 計算量と契約

両シートと目標のセル数合計を $G$、1 の数を $A,B,T$、合法候補数を $U,V$ とする。時間 $O(G+T(A+B)+UA+UV(B+1))$、空間 $O(G+U+V)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
