---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_mesh_and_incidence.cpp
    title: tests/daily_mesh_and_incidence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/GridIslandStats.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridIslandStats.hpp
  bundledCode: "#line 2 \"daily/geometry/GridIslandStats.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridIslandStats.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct GridIsland {\n    std::uint64_t area,perimeter;\n    std::size_t\
    \ top,bottom,left,right;\n};\nstruct GridIslandStats {\n    static constexpr auto\
    \ none=std::numeric_limits<std::size_t>::max();\n    std::vector<std::vector<std::size_t>>\
    \ labels;\n    std::vector<GridIsland> islands;\n};\n\n// Four-neighbor islands\
    \ of true cells; perimeter includes sides bordering holes.\ninline GridIslandStats\
    \ grid_island_stats(const std::vector<std::vector<bool>>& occupied){\n    const\
    \ auto h=occupied.size(),w=occupied.empty()?0:occupied.front().size();\n    constexpr\
    \ std::uint64_t lim=std::numeric_limits<std::uint64_t>::max()/4;\n    if(w&&h>lim/w)throw\
    \ std::length_error(\"island grid too large\");\n    GridIslandStats out;\n  \
    \  out.labels.reserve(h);\n    for(const auto& row:occupied){\n        if(row.size()!=w)throw\
    \ std::invalid_argument(\"ragged island grid\");\n        out.labels.emplace_back(w,GridIslandStats::none);\n\
    \    }\n    std::vector<std::pair<std::size_t,std::size_t>> q;\n    for(std::size_t\
    \ i=0;i<h;++i)for(std::size_t j=0;j<w;++j){\n        if(!occupied[i][j]||out.labels[i][j]!=GridIslandStats::none)continue;\n\
    \        const auto id=out.islands.size();\n        GridIsland shape{0,0,i,i+1,j,j+1};\n\
    \        out.labels[i][j]=id;\n        q.clear();q.emplace_back(i,j);\n      \
    \  const auto enqueue=[&](auto r,auto c){\n            if(!occupied[r][c]){++shape.perimeter;return;}\n\
    \            if(out.labels[r][c]==GridIslandStats::none){\n                out.labels[r][c]=id;q.emplace_back(r,c);\n\
    \            }\n        };\n        for(std::size_t k=0;k<q.size();++k){\n   \
    \         auto [r,c]=q[k];\n            ++shape.area;\n            shape.top=std::min(shape.top,r);shape.bottom=std::max(shape.bottom,r+1);\n\
    \            shape.left=std::min(shape.left,c);shape.right=std::max(shape.right,c+1);\n\
    \            if(r==0)++shape.perimeter;else enqueue(r-1,c);\n            if(r+1==h)++shape.perimeter;else\
    \ enqueue(r+1,c);\n            if(c==0)++shape.perimeter;else enqueue(r,c-1);\n\
    \            if(c+1==w)++shape.perimeter;else enqueue(r,c+1);\n        }\n   \
    \     out.islands.push_back(shape);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridIslandStats.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/GridIslandStats.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct GridIsland {\n    std::uint64_t area,perimeter;\n    std::size_t\
    \ top,bottom,left,right;\n};\nstruct GridIslandStats {\n    static constexpr auto\
    \ none=std::numeric_limits<std::size_t>::max();\n    std::vector<std::vector<std::size_t>>\
    \ labels;\n    std::vector<GridIsland> islands;\n};\n\n// Four-neighbor islands\
    \ of true cells; perimeter includes sides bordering holes.\ninline GridIslandStats\
    \ grid_island_stats(const std::vector<std::vector<bool>>& occupied){\n    const\
    \ auto h=occupied.size(),w=occupied.empty()?0:occupied.front().size();\n    constexpr\
    \ std::uint64_t lim=std::numeric_limits<std::uint64_t>::max()/4;\n    if(w&&h>lim/w)throw\
    \ std::length_error(\"island grid too large\");\n    GridIslandStats out;\n  \
    \  out.labels.reserve(h);\n    for(const auto& row:occupied){\n        if(row.size()!=w)throw\
    \ std::invalid_argument(\"ragged island grid\");\n        out.labels.emplace_back(w,GridIslandStats::none);\n\
    \    }\n    std::vector<std::pair<std::size_t,std::size_t>> q;\n    for(std::size_t\
    \ i=0;i<h;++i)for(std::size_t j=0;j<w;++j){\n        if(!occupied[i][j]||out.labels[i][j]!=GridIslandStats::none)continue;\n\
    \        const auto id=out.islands.size();\n        GridIsland shape{0,0,i,i+1,j,j+1};\n\
    \        out.labels[i][j]=id;\n        q.clear();q.emplace_back(i,j);\n      \
    \  const auto enqueue=[&](auto r,auto c){\n            if(!occupied[r][c]){++shape.perimeter;return;}\n\
    \            if(out.labels[r][c]==GridIslandStats::none){\n                out.labels[r][c]=id;q.emplace_back(r,c);\n\
    \            }\n        };\n        for(std::size_t k=0;k<q.size();++k){\n   \
    \         auto [r,c]=q[k];\n            ++shape.area;\n            shape.top=std::min(shape.top,r);shape.bottom=std::max(shape.bottom,r+1);\n\
    \            shape.left=std::min(shape.left,c);shape.right=std::max(shape.right,c+1);\n\
    \            if(r==0)++shape.perimeter;else enqueue(r-1,c);\n            if(r+1==h)++shape.perimeter;else\
    \ enqueue(r+1,c);\n            if(c==0)++shape.perimeter;else enqueue(r,c-1);\n\
    \            if(c+1==w)++shape.perimeter;else enqueue(r,c+1);\n        }\n   \
    \     out.islands.push_back(shape);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/GridIslandStats.hpp
  requiredBy:
  - tests/daily_mesh_and_incidence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/GridIslandStats.hpp
layout: document
title: "\u4E8C\u5024\u683C\u5B50\u306E4\u8FD1\u508D\u9023\u7D50\u6210\u5206\u30FB\u9762\
  \u7A4D\u30FB\u5468\u9577\u30FB\u5916\u63A5\u77E9\u5F62"
---

## 問題

真偽グリッドに対して、上下左右で連結した真の成分を識別し、それぞれの面積・周長・外接枠を求める。

## API

- `grid_island_stats(occupied)`：`labels` はマスごとの成分番号。偽のマスは `GridIslandStats::none`。成分番号は0始まりで、その成分の最初のマスの行・列の辞書順に割り当てる。斜めに接するだけのマスは繋がらない。
- `islands[id]` は `area, perimeter, top, bottom, left, right`。面積はマス数、周長は行列外または偽のマスに面する辺の数で、穴も含む。外接枠は行 $[\texttt{top},\texttt{bottom})$ と列 $[\texttt{left},\texttt{right})$。

入力は長方形の `vector<vector<bool>>`。行幅が揃わなければ `std::invalid_argument`、$4HW$ が符号なし64ビットに収まらなければ `std::length_error`。幅0でも行数分の空のラベル列を返す。

## 計算量

高さ $H$、幅 $W$ に対して、時間・領域は $O(HW)$。幅0なら行ごとの空列を返すので $O(H)$、高さ0なら $O(1)$。

## 適用例

「海と陸の二値地図から島に番号を振り、どの島の海岸線が最も長いかを調べる」。
