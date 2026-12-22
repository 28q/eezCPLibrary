---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dimer_svd_and_annealing.cpp
    title: tests/daily_dimer_svd_and_annealing.cpp
  - icon: ':warning:'
    path: verify/custom/cses-counting-tilings.cpp
    title: verify/custom/cses-counting-tilings.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/GridDimerCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/GridDimerCover.hpp
  bundledCode: "#line 2 \"daily/dp/GridDimerCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/GridDimerCover.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <string>\n\
    #include <vector>\n\nnamespace eez::daily {\nenum class GridDimerPlacement { Monomer,\
    \ Horizontal, Vertical };\n\n// Blocked cells are '#'; all other cells must be\
    \ covered by a weighted piece.\ntemplate<class T,class Weight>\nT weighted_grid_dimer_cover(const\
    \ std::vector<std::string>& grid,Weight weight,\n                            const\
    \ T& zero=T{0},const T& one=T{1},\n                            std::size_t state_budget=1<<20)\
    \ {\n    using I=std::size_t;\n    if(grid.empty()) return one;\n    const auto\
    \ h=grid.size(),w=grid.front().size();\n    for(const auto& row:grid) {\n    \
    \    if(row.size()!=w) throw std::invalid_argument(\"ragged dimer grid\");\n \
    \       for(auto x:row) if(x!='.' && x!='#') throw std::invalid_argument(\"invalid\
    \ dimer cell\");\n    }\n    if(!w) return one;\n    if(w>=std::numeric_limits<I>::digits\
    \ || (I{1}<<w)>state_budget)\n        throw std::length_error(\"dimer frontier\
    \ budget exceeded\");\n    const auto count=I{1}<<w,high=count/2;\n    std::vector<T>\
    \ dp(count,zero),next(count,zero);\n    dp[0]=one;\n    using P=GridDimerPlacement;\n\
    \    for(I i=0;i<h;++i) for(I j=0;j<w;++j) {\n        const bool free=grid[i][j]=='.';\n\
    \        const auto a=free?weight(i,j,P::Monomer):zero;\n        const auto b=free\
    \ && j+1<w && grid[i][j+1]=='.'?weight(i,j,P::Horizontal):zero;\n        const\
    \ auto c=free && i+1<h && grid[i+1][j]=='.'?weight(i,j,P::Vertical):zero;\n  \
    \      const bool monomer=!(a==zero),horizontal=!(b==zero),vertical=!(c==zero);\n\
    \        for(auto& x:next) x=zero;\n        for(I mask=0;mask<count;++mask) {\n\
    \            if(dp[mask]==zero) continue;\n            const auto shift=mask>>1;\n\
    \            if(mask&1) { if(free) next[shift]=next[shift]+dp[mask]; }\n     \
    \       else if(!free) next[shift]=next[shift]+dp[mask];\n            else {\n\
    \                if(monomer) next[shift]=next[shift]+dp[mask]*a;\n           \
    \     if(horizontal && !(mask&2)) next[shift|1]=next[shift|1]+dp[mask]*b;\n  \
    \              if(vertical) next[shift|high]=next[shift|high]+dp[mask]*c;\n  \
    \          }\n        }\n        dp.swap(next);\n    }\n    return dp[0];\n}\n\
    \ntemplate<class T>\nT count_domino_tilings(const std::vector<std::string>& grid,std::size_t\
    \ state_budget=1<<20) {\n    return weighted_grid_dimer_cover<T>(grid,[](std::size_t,std::size_t,GridDimerPlacement\
    \ p) {\n        return p==GridDimerPlacement::Monomer?T{0}:T{1};\n    },T{0},T{1},state_budget);\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/GridDimerCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/GridDimerCover.hpp.html\n#include\
    \ <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <string>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nenum class GridDimerPlacement { Monomer,\
    \ Horizontal, Vertical };\n\n// Blocked cells are '#'; all other cells must be\
    \ covered by a weighted piece.\ntemplate<class T,class Weight>\nT weighted_grid_dimer_cover(const\
    \ std::vector<std::string>& grid,Weight weight,\n                            const\
    \ T& zero=T{0},const T& one=T{1},\n                            std::size_t state_budget=1<<20)\
    \ {\n    using I=std::size_t;\n    if(grid.empty()) return one;\n    const auto\
    \ h=grid.size(),w=grid.front().size();\n    for(const auto& row:grid) {\n    \
    \    if(row.size()!=w) throw std::invalid_argument(\"ragged dimer grid\");\n \
    \       for(auto x:row) if(x!='.' && x!='#') throw std::invalid_argument(\"invalid\
    \ dimer cell\");\n    }\n    if(!w) return one;\n    if(w>=std::numeric_limits<I>::digits\
    \ || (I{1}<<w)>state_budget)\n        throw std::length_error(\"dimer frontier\
    \ budget exceeded\");\n    const auto count=I{1}<<w,high=count/2;\n    std::vector<T>\
    \ dp(count,zero),next(count,zero);\n    dp[0]=one;\n    using P=GridDimerPlacement;\n\
    \    for(I i=0;i<h;++i) for(I j=0;j<w;++j) {\n        const bool free=grid[i][j]=='.';\n\
    \        const auto a=free?weight(i,j,P::Monomer):zero;\n        const auto b=free\
    \ && j+1<w && grid[i][j+1]=='.'?weight(i,j,P::Horizontal):zero;\n        const\
    \ auto c=free && i+1<h && grid[i+1][j]=='.'?weight(i,j,P::Vertical):zero;\n  \
    \      const bool monomer=!(a==zero),horizontal=!(b==zero),vertical=!(c==zero);\n\
    \        for(auto& x:next) x=zero;\n        for(I mask=0;mask<count;++mask) {\n\
    \            if(dp[mask]==zero) continue;\n            const auto shift=mask>>1;\n\
    \            if(mask&1) { if(free) next[shift]=next[shift]+dp[mask]; }\n     \
    \       else if(!free) next[shift]=next[shift]+dp[mask];\n            else {\n\
    \                if(monomer) next[shift]=next[shift]+dp[mask]*a;\n           \
    \     if(horizontal && !(mask&2)) next[shift|1]=next[shift|1]+dp[mask]*b;\n  \
    \              if(vertical) next[shift|high]=next[shift|high]+dp[mask]*c;\n  \
    \          }\n        }\n        dp.swap(next);\n    }\n    return dp[0];\n}\n\
    \ntemplate<class T>\nT count_domino_tilings(const std::vector<std::string>& grid,std::size_t\
    \ state_budget=1<<20) {\n    return weighted_grid_dimer_cover<T>(grid,[](std::size_t,std::size_t,GridDimerPlacement\
    \ p) {\n        return p==GridDimerPlacement::Monomer?T{0}:T{1};\n    },T{0},T{1},state_budget);\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/GridDimerCover.hpp
  requiredBy:
  - verify/custom/cses-counting-tilings.cpp
  - tests/daily_dimer_svd_and_annealing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/GridDimerCover.hpp
layout: document
title: "\u969C\u5BB3\u7269\u4ED8\u304D\u683C\u5B50\u306E\u91CD\u307F\u4ED8\u304D\u30C9\
  \u30DF\u30CE\u88AB\u8986"
---

## 問題

障害物付きの格子と、各配置の重みが与えられる。空きマスをドミノ、必要なら一マスの駒で被覆する方法の重み和を求める。

## API

`weighted_grid_dimer_cover<T>(grid,weight[,zero,one,state_budget]), count_domino_tilings<T>(grid[,state_budget])`

`.` は空きマス、`#` は障害物。`weight(i,j,placement)` は、左端または上端がそのマスである駒の重みを返す。
一マス駒を禁止する場合、その重みを 0 にする。通常のドミノ個数版では横置き・縦置きの重みを 1 にする。
\(H,W\) は行・列。状態数が予算を越えると例外。幅が大きいときは、そのままの向きで処理できるか確認する。

[CSES Counting Tilings](https://cses.fi/problemset/task/2181/) は障害物なし・ドミノだけの例。

## 計算量

時間 \(O(HW2^W)\)、追加領域 \(O(2^W)\)。

## 使用例

~~~cpp
#include "daily/dp/GridDimerCover.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<std::string> board{"...","..."};
    assert(eez::daily::count_domino_tilings<long long>(board)==3);
}
~~~
