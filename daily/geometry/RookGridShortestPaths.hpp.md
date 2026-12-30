---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_plane_and_rook.cpp
    title: tests/daily_plane_and_rook.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/RookGridShortestPaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RookGridShortestPaths.hpp
  bundledCode: "#line 2 \"daily/geometry/RookGridShortestPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/RookGridShortestPaths.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass RookGridShortestPaths\
    \ {\n    std::size_t h_,w_;\n    std::vector<std::int32_t> dist_;\n    std::vector<std::size_t>\
    \ parent_;\n    std::size_t cell(std::size_t r,std::size_t c)const{\n        if(r>=h_||c>=w_)throw\
    \ std::out_of_range(\"rook grid cell\");\n        return r*w_+c;\n    }\npublic:\n\
    \    using Cell=std::pair<std::size_t,std::size_t>;\n\n    // True cells are passable.\
    \ A move traverses any positive unobstructed axial distance.\n    RookGridShortestPaths(const\
    \ std::vector<std::vector<bool>>& free,std::size_t r,std::size_t c)\n        :h_(free.size()),w_(free.empty()?0:free.front().size()){\n\
    \        if(!h_||!w_||h_>static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max())/w_)\n\
    \            throw std::invalid_argument(\"invalid rook grid dimensions\");\n\
    \        for(const auto& row:free)if(row.size()!=w_)throw std::invalid_argument(\"\
    ragged rook grid\");\n        const auto start=cell(r,c);\n        if(!free[r][c])throw\
    \ std::invalid_argument(\"blocked rook grid source\");\n        const auto n=h_*w_;\n\
    \        dist_.assign(n,-1);parent_.assign(n,n);\n        struct Run{std::size_t\
    \ lo,hi;};\n        std::vector<Run> rows(n),cols(n);\n        std::vector<std::size_t>\
    \ row_next(n+1),col_next(n+1);\n        row_next[n]=col_next[n]=n;\n        for(std::size_t\
    \ i=0;i<h_;++i)for(std::size_t lo=0;lo<w_;){\n            if(!free[i][lo]){++lo;continue;}\n\
    \            auto hi=lo+1;\n            while(hi<w_&&free[i][hi])++hi;\n     \
    \       for(auto j=lo;j<hi;++j)rows[i*w_+j]={i*w_+lo,i*w_+hi};\n            lo=hi;\n\
    \        }\n        for(std::size_t j=0;j<w_;++j)for(std::size_t lo=0;lo<h_;){\n\
    \            if(!free[lo][j]){++lo;continue;}\n            auto hi=lo+1;\n   \
    \         while(hi<h_&&free[hi][j])++hi;\n            for(auto i=lo;i<hi;++i)cols[j*h_+i]={j*h_+lo,j*h_+hi};\n\
    \            lo=hi;\n        }\n        for(auto i=n;i-->0;){\n            row_next[i]=free[i/w_][i%w_]?i:row_next[i+1];\n\
    \            col_next[i]=free[i%h_][i/h_]?i:col_next[i+1];\n        }\n      \
    \  const auto find=[](auto& next,std::size_t x){\n            while(next[x]!=x){next[x]=next[next[x]];x=next[x];}\n\
    \            return x;\n        };\n        std::vector<std::size_t> q;\n    \
    \    const auto discover=[&](auto p,auto before,std::int32_t d){\n           \
    \ const auto t=(p%w_)*h_+p/w_;\n            row_next[p]=find(row_next,p+1);\n\
    \            col_next[t]=find(col_next,t+1);\n            dist_[p]=d;parent_[p]=before;q.push_back(p);\n\
    \        };\n        discover(start,n,0);\n        for(std::size_t a=0;a<q.size();++a){\n\
    \            auto p=q[a], t=(p%w_)*h_+p/w_;\n            auto [l,rh]=rows[p];\n\
    \            for(auto v=find(row_next,l);v<rh;v=find(row_next,v))discover(v,p,dist_[p]+1);\n\
    \            auto [u,ch]=cols[t];\n            for(auto v=find(col_next,u);v<ch;v=find(col_next,v))\n\
    \                discover((v%h_)*w_+v/h_,p,dist_[p]+1);\n        }\n    }\n\n\
    \    std::int32_t distance(std::size_t r,std::size_t c)const{return dist_[cell(r,c)];}\n\
    \    std::vector<Cell> path(std::size_t r,std::size_t c)const{\n        auto p=cell(r,c);\n\
    \        if(dist_[p]<0)return {};\n        std::vector<Cell> ans;\n        for(;p!=parent_.size();p=parent_[p])ans.emplace_back(p/w_,p%w_);\n\
    \        return {ans.rbegin(),ans.rend()};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RookGridShortestPaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/RookGridShortestPaths.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass RookGridShortestPaths\
    \ {\n    std::size_t h_,w_;\n    std::vector<std::int32_t> dist_;\n    std::vector<std::size_t>\
    \ parent_;\n    std::size_t cell(std::size_t r,std::size_t c)const{\n        if(r>=h_||c>=w_)throw\
    \ std::out_of_range(\"rook grid cell\");\n        return r*w_+c;\n    }\npublic:\n\
    \    using Cell=std::pair<std::size_t,std::size_t>;\n\n    // True cells are passable.\
    \ A move traverses any positive unobstructed axial distance.\n    RookGridShortestPaths(const\
    \ std::vector<std::vector<bool>>& free,std::size_t r,std::size_t c)\n        :h_(free.size()),w_(free.empty()?0:free.front().size()){\n\
    \        if(!h_||!w_||h_>static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max())/w_)\n\
    \            throw std::invalid_argument(\"invalid rook grid dimensions\");\n\
    \        for(const auto& row:free)if(row.size()!=w_)throw std::invalid_argument(\"\
    ragged rook grid\");\n        const auto start=cell(r,c);\n        if(!free[r][c])throw\
    \ std::invalid_argument(\"blocked rook grid source\");\n        const auto n=h_*w_;\n\
    \        dist_.assign(n,-1);parent_.assign(n,n);\n        struct Run{std::size_t\
    \ lo,hi;};\n        std::vector<Run> rows(n),cols(n);\n        std::vector<std::size_t>\
    \ row_next(n+1),col_next(n+1);\n        row_next[n]=col_next[n]=n;\n        for(std::size_t\
    \ i=0;i<h_;++i)for(std::size_t lo=0;lo<w_;){\n            if(!free[i][lo]){++lo;continue;}\n\
    \            auto hi=lo+1;\n            while(hi<w_&&free[i][hi])++hi;\n     \
    \       for(auto j=lo;j<hi;++j)rows[i*w_+j]={i*w_+lo,i*w_+hi};\n            lo=hi;\n\
    \        }\n        for(std::size_t j=0;j<w_;++j)for(std::size_t lo=0;lo<h_;){\n\
    \            if(!free[lo][j]){++lo;continue;}\n            auto hi=lo+1;\n   \
    \         while(hi<h_&&free[hi][j])++hi;\n            for(auto i=lo;i<hi;++i)cols[j*h_+i]={j*h_+lo,j*h_+hi};\n\
    \            lo=hi;\n        }\n        for(auto i=n;i-->0;){\n            row_next[i]=free[i/w_][i%w_]?i:row_next[i+1];\n\
    \            col_next[i]=free[i%h_][i/h_]?i:col_next[i+1];\n        }\n      \
    \  const auto find=[](auto& next,std::size_t x){\n            while(next[x]!=x){next[x]=next[next[x]];x=next[x];}\n\
    \            return x;\n        };\n        std::vector<std::size_t> q;\n    \
    \    const auto discover=[&](auto p,auto before,std::int32_t d){\n           \
    \ const auto t=(p%w_)*h_+p/w_;\n            row_next[p]=find(row_next,p+1);\n\
    \            col_next[t]=find(col_next,t+1);\n            dist_[p]=d;parent_[p]=before;q.push_back(p);\n\
    \        };\n        discover(start,n,0);\n        for(std::size_t a=0;a<q.size();++a){\n\
    \            auto p=q[a], t=(p%w_)*h_+p/w_;\n            auto [l,rh]=rows[p];\n\
    \            for(auto v=find(row_next,l);v<rh;v=find(row_next,v))discover(v,p,dist_[p]+1);\n\
    \            auto [u,ch]=cols[t];\n            for(auto v=find(col_next,u);v<ch;v=find(col_next,v))\n\
    \                discover((v%h_)*w_+v/h_,p,dist_[p]+1);\n        }\n    }\n\n\
    \    std::int32_t distance(std::size_t r,std::size_t c)const{return dist_[cell(r,c)];}\n\
    \    std::vector<Cell> path(std::size_t r,std::size_t c)const{\n        auto p=cell(r,c);\n\
    \        if(dist_[p]<0)return {};\n        std::vector<Cell> ans;\n        for(;p!=parent_.size();p=parent_[p])ans.emplace_back(p/w_,p%w_);\n\
    \        return {ans.rbegin(),ans.rend()};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/RookGridShortestPaths.hpp
  requiredBy:
  - tests/daily_plane_and_rook.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/RookGridShortestPaths.hpp
layout: document
title: "\u969C\u5BB3\u7269\u4ED8\u304D\u683C\u5B50\u306E\u6C34\u5E73\u30FB\u5782\u76F4\
  \u76F4\u7DDA\u79FB\u52D5\u306E\u6700\u5C0F\u56DE\u6570"
---

障害物付き格子と始点に対し、障害物を越えず同じ行または列を任意の正距離進む操作の最小回数と各移動の端点列を求める。

## API

- `eez::daily::RookGridShortestPaths(free,row,column)`：`free` は空でない長方形の `vector<vector<bool>>`、真が通行可。座標は0始まり。1回で同じ行・列を正の距離だけ進めるが、途中を含めてすべてのマスが通行可能でなければならない。
- `distance(r,c)`：最小移動回数を `int32_t` で返す。始点なら0、障害物または到達不能なら `-1`。
- `path(r,c)`：最短経路の端点を0始まりの `(行,列)` で返す。1回の移動で通過した中間マスは含めず、結果の長さは「移動回数+1」。始点への経路は始点だけ、障害物や到達不能なら空。

総マス数 $S$ は $2^{31}-1$ 以下。始点または照会点が範囲外なら `out_of_range`。空グリッド・列幅0・サイズ上限超過・不揃いな行幅・始点が障害物の場合は `invalid_argument`。
未発見のマスを行・列ごとに飛ばしながら BFS する。
構築時間 $O(S\log S)$、領域 $O(S)$、距離照会 $O(1)$、経路復元は出力長に比例する。

マスが $1$ 個以下なら構築は定数時間。

## 適用例

「迷路の飛車を障害物を越えずに動かし、ゴールまでの最小手数を求める」。

## 使用例

~~~cpp
#include "daily/geometry/RookGridShortestPaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<bool>> a{ {true, false, true}, {true, true, true}};
    const RookGridShortestPaths paths(a, 0, 0);
    assert(paths.distance(0, 2) == 3 && paths.path(0, 2).size() == 4);
    assert(paths.distance(0, 1) == -1 && paths.path(0, 1).empty());
}
~~~
