---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_04.cpp
    title: tests/sequence_transforms/range_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleStrokePalette.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleStrokePalette.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleStrokePalette.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleStrokePalette.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct SinglePaletteStroke\
    \ {std::size_t left,right;int color;};\n// Starting from background 0, paint every\
    \ positive final color at most once,\n// using one contiguous interval per color.\
    \ Background cannot be painted.\ninline std::optional<std::vector<SinglePaletteStroke>>\
    \ single_stroke_palette(std::span<const int> q){\n    std::map<int,std::size_t>\
    \ last;for(std::size_t i=0;i<q.size();++i){if(q[i]<0)return std::nullopt;last[q[i]]=i;}\n\
    \    std::vector<int> stack;std::map<int,bool> used;std::vector<SinglePaletteStroke>\
    \ result;\n    for(std::size_t i=0;i<q.size();++i){\n        const int c=q[i];\n\
    \        if(!c){if(!stack.empty())return std::nullopt;continue;}\n        if(!used[c]){used[c]=true;stack.push_back(c);result.push_back({i,last[c]+1,c});}\n\
    \        if(stack.back()!=c)return std::nullopt;\n        if(i==last[c])stack.pop_back();\n\
    \    }\n    return result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleStrokePalette.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleStrokePalette.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct SinglePaletteStroke\
    \ {std::size_t left,right;int color;};\n// Starting from background 0, paint every\
    \ positive final color at most once,\n// using one contiguous interval per color.\
    \ Background cannot be painted.\ninline std::optional<std::vector<SinglePaletteStroke>>\
    \ single_stroke_palette(std::span<const int> q){\n    std::map<int,std::size_t>\
    \ last;for(std::size_t i=0;i<q.size();++i){if(q[i]<0)return std::nullopt;last[q[i]]=i;}\n\
    \    std::vector<int> stack;std::map<int,bool> used;std::vector<SinglePaletteStroke>\
    \ result;\n    for(std::size_t i=0;i<q.size();++i){\n        const int c=q[i];\n\
    \        if(!c){if(!stack.empty())return std::nullopt;continue;}\n        if(!used[c]){used[c]=true;stack.push_back(c);result.push_back({i,last[c]+1,c});}\n\
    \        if(stack.back()!=c)return std::nullopt;\n        if(i==last[c])stack.pop_back();\n\
    \    }\n    return result;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleStrokePalette.hpp
  requiredBy:
  - tests/sequence_transforms/range_04.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleStrokePalette.hpp
layout: document
title: "\u5404\u6B63\u306E\u5024\u3092\u9AD8\u30051\u56DE\u4F7F\u3046\u533A\u9593\u4E00\
  \u62EC\u4EE3\u5165\u306B\u3088\u308B\u5217\u69CB\u6210"
---

背景色 0 の列に各正の色を高々一度ずつ区間塗りし、指定された配色を作る。 一色一手の塗装順と区間。

## API

`eez::daily::single_stroke_palette(q)`

色は 0 以上。0 は塗料ではなく、最後まで未塗装の背景。負の色または不可能な配色は `std::nullopt`。

**計算量：** 異なる色数 $C$ として $O(N\log(C+1))$ 時間、$O(C)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SingleStrokePalette.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> q{1,2,2,1,0,3};
    assert(single_stroke_palette(q)->size()==3);
    assert(!single_stroke_palette(std::vector<int>{1,2,1,2}));
}
~~~

## 成立する理由

ある色の最初と最後の出現の間は、その色の一筆に含まれる。塗る範囲をこの区間に縮めても最終色は変わらない。重なる色区間は入れ子になり、ある点では現在開いている一番内側の色だけが見える必要がある。初出で積み、最終出現で外す走査でこの条件を検査する。初出順に各最小区間を塗れば十分。
