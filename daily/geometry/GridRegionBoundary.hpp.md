---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/OrthogonalPolygonBoolean.hpp
    title: "\u76F4\u4EA4\u591A\u89D2\u5F62\u306E\u8AD6\u7406\u6F14\u7B97\u3068\u5883\
      \u754C\u8F2A\u90ED"
  - icon: ':warning:'
    path: tests/daily_curve_and_box.cpp
    title: tests/daily_curve_and_box.cpp
  - icon: ':warning:'
    path: tests/daily_sweep_and_contours.cpp
    title: tests/daily_sweep_and_contours.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/GridRegionBoundary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridRegionBoundary.hpp
  bundledCode: "#line 2 \"daily/geometry/GridRegionBoundary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridRegionBoundary.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nusing GridCorner=std::pair<std::size_t,std::size_t>;\
    \ // (row,column), row grows with y\n\n// Contours oriented with occupied cells\
    \ on the left. At diagonal contacts use 4-connectivity.\ninline std::vector<std::vector<GridCorner>>\n\
    grid_region_boundary(const std::vector<std::vector<bool>>& occupied){\n    const\
    \ auto h=occupied.size(), w=occupied.empty()?0:occupied.front().size();\n    constexpr\
    \ auto limit=std::numeric_limits<std::size_t>::max();\n    if(w==limit||h==limit||h+1>limit/(w+1))throw\
    \ std::length_error(\"grid boundary dimensions\");\n    for(const auto& a:occupied)if(a.size()!=w)throw\
    \ std::invalid_argument(\"ragged boundary grid\");\n    if(h==0||w==0)return {};\n\
    \    const auto stride=w+1,n=(h+1)*stride;\n    std::vector<std::uint8_t> out(n),visited(n);\n\
    \    const auto index=[&](std::size_t r,std::size_t c){return r*stride+c;};\n\
    \    for(std::size_t r=0;r<h;++r)for(std::size_t c=0;c<w;++c)if(occupied[r][c]){\n\
    \        if(r==0||!occupied[r-1][c])out[index(r,c)]|=1;\n        if(c+1==w||!occupied[r][c+1])out[index(r,c+1)]|=2;\n\
    \        if(r+1==h||!occupied[r+1][c])out[index(r+1,c+1)]|=4;\n        if(c==0||!occupied[r][c-1])out[index(r+1,c)]|=8;\n\
    \    }\n    const auto advance=[&](std::size_t v,int d){\n        if(d==0)return\
    \ v+1;\n        if(d==1)return v+stride;\n        if(d==2)return v-1;\n      \
    \  return v-stride;\n    };\n    std::vector<std::vector<GridCorner>> answer;\n\
    \    for(std::size_t i=0;i<n;++i)for(int start=0;start<4;++start){\n        const\
    \ auto mask=(1u<<start);\n        if(!(out[i]&mask)||(visited[i]&mask))continue;\n\
    \        auto v=i;int d=start;\n        auto& ring=answer.emplace_back();\n  \
    \      do{\n            ring.emplace_back(v/stride,v%stride);\n            visited[v]|=1u<<d;\n\
    \            v=advance(v,d);\n            for(int turn:{1,0,3}){\n           \
    \     auto k=(d+turn)%4;\n                if(out[v]&(1u<<k)){d=k;break;}\n   \
    \         }\n        }while(v!=i||d!=start);\n    }\n    return answer;\n}\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridRegionBoundary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/GridRegionBoundary.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nusing GridCorner=std::pair<std::size_t,std::size_t>;\
    \ // (row,column), row grows with y\n\n// Contours oriented with occupied cells\
    \ on the left. At diagonal contacts use 4-connectivity.\ninline std::vector<std::vector<GridCorner>>\n\
    grid_region_boundary(const std::vector<std::vector<bool>>& occupied){\n    const\
    \ auto h=occupied.size(), w=occupied.empty()?0:occupied.front().size();\n    constexpr\
    \ auto limit=std::numeric_limits<std::size_t>::max();\n    if(w==limit||h==limit||h+1>limit/(w+1))throw\
    \ std::length_error(\"grid boundary dimensions\");\n    for(const auto& a:occupied)if(a.size()!=w)throw\
    \ std::invalid_argument(\"ragged boundary grid\");\n    if(h==0||w==0)return {};\n\
    \    const auto stride=w+1,n=(h+1)*stride;\n    std::vector<std::uint8_t> out(n),visited(n);\n\
    \    const auto index=[&](std::size_t r,std::size_t c){return r*stride+c;};\n\
    \    for(std::size_t r=0;r<h;++r)for(std::size_t c=0;c<w;++c)if(occupied[r][c]){\n\
    \        if(r==0||!occupied[r-1][c])out[index(r,c)]|=1;\n        if(c+1==w||!occupied[r][c+1])out[index(r,c+1)]|=2;\n\
    \        if(r+1==h||!occupied[r+1][c])out[index(r+1,c+1)]|=4;\n        if(c==0||!occupied[r][c-1])out[index(r+1,c)]|=8;\n\
    \    }\n    const auto advance=[&](std::size_t v,int d){\n        if(d==0)return\
    \ v+1;\n        if(d==1)return v+stride;\n        if(d==2)return v-1;\n      \
    \  return v-stride;\n    };\n    std::vector<std::vector<GridCorner>> answer;\n\
    \    for(std::size_t i=0;i<n;++i)for(int start=0;start<4;++start){\n        const\
    \ auto mask=(1u<<start);\n        if(!(out[i]&mask)||(visited[i]&mask))continue;\n\
    \        auto v=i;int d=start;\n        auto& ring=answer.emplace_back();\n  \
    \      do{\n            ring.emplace_back(v/stride,v%stride);\n            visited[v]|=1u<<d;\n\
    \            v=advance(v,d);\n            for(int turn:{1,0,3}){\n           \
    \     auto k=(d+turn)%4;\n                if(out[v]&(1u<<k)){d=k;break;}\n   \
    \         }\n        }while(v!=i||d!=start);\n    }\n    return answer;\n}\n\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/GridRegionBoundary.hpp
  requiredBy:
  - tests/daily_curve_and_box.cpp
  - tests/daily_sweep_and_contours.cpp
  - daily/geometry/OrthogonalPolygonBoolean.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/GridRegionBoundary.hpp
layout: document
title: "\u4E8C\u5024\u683C\u5B50\u306E\u9818\u57DF\u5883\u754C\u9589\u8DEF\u30FB\u7A74\
  \u30FB\u659C\u3081\u63A5\u89E6"
---

真偽値の長方形グリッドに対して、真のマスの和集合の境界を、格子の角を結ぶ単位辺の閉路として列挙する。

## API

- `eez::daily::grid_region_boundary(occupied)`：格子の角の座標を `(row,column)` の列で返す。マスの添字ではなく、行は0～$H$、列は0～$W$ の角。始点を末尾に繰り返さないので、最後の角から先頭へも辺を張る。
- 横軸を列、縦軸を上向きに増える行番号とすると、辺をたどる左側が真のマス。外周は反時計回り、穴は時計回り。行が画面下向きに増える表示では見かけの回転方向が逆になる。
- 斜めの角だけで接触する箇所では、真を辺共有でつなぐ4近傍として進路を選ぶ。輪郭は辺を重複しないが、角を同じ輪郭が再訪する場合はある。出力順は未規定。

`occupied` は長方形の `vector<vector<bool>>`。行長が異なれば `invalid_argument`、格子の角の個数が `size_t` に収まらなければ `length_error`。真のマスがなければ空。
時間・領域は $O(HW)$。列幅 $0$ でも行の検査に $O(H)$。境界辺を1単位ずつ返すため、長く真っすぐな辺も途中の格子の角を含む。

## 適用例

「ビットマップの塗りつぶしから外周と穴の格子辺を復元する」。

## 使用例

~~~cpp
#include "daily/geometry/GridRegionBoundary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<bool>> a{ {true, false}, {false, true}};
    const auto borders = grid_region_boundary(a);
    assert(borders.size() == 2 && borders[0].size() == 4 && borders[1].size() == 4);
}
~~~
