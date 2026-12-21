---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dyadic_field_and_cover.cpp
    title: tests/daily_dyadic_field_and_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/ExactCoverDLX.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ExactCoverDLX.hpp
  bundledCode: "#line 2 \"daily/optimization/ExactCoverDLX.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/ExactCoverDLX.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass ExactCoverDLX\
    \ {\n    using I=std::size_t;\n    struct Link { I l,r,u,d,col,row; };\n    std::vector<Link>\
    \ link_;\n    std::vector<I> size_;\n\n    struct Search {\n        std::vector<Link>\
    \ a;\n        std::vector<I> size, path;\n\n        void cover(I c) {\n      \
    \      a[a[c].l].r=a[c].r; a[a[c].r].l=a[c].l;\n            for(I i=a[c].d;i!=c;i=a[i].d)\n\
    \                for(I j=a[i].r;j!=i;j=a[j].r) {\n                    a[a[j].u].d=a[j].d;\
    \ a[a[j].d].u=a[j].u;\n                    --size[a[j].col];\n               \
    \ }\n        }\n\n        void uncover(I c) {\n            for(I i=a[c].u;i!=c;i=a[i].u)\n\
    \                for(I j=a[i].l;j!=i;j=a[j].l) {\n                    a[a[j].u].d=j;\
    \ a[a[j].d].u=j;\n                    ++size[a[j].col];\n                }\n \
    \           a[a[c].l].r=c; a[a[c].r].l=c;\n        }\n\n        template<class\
    \ Visit>\n        bool dfs(Visit& visit) {\n            if(!a[0].r) return visit(std::span<const\
    \ I>(path));\n            auto c=a[0].r;\n            for(auto j=a[c].r;j;j=a[j].r)\
    \ if(size[j]<size[c]) c=j;\n            if(!size[c]) return true;\n          \
    \  cover(c);\n            for(I i=a[c].d;i!=c;i=a[i].d) {\n                path.push_back(a[i].row);\n\
    \                for(I j=a[i].r;j!=i;j=a[j].r) cover(a[j].col);\n            \
    \    if(!dfs(visit)) return false;\n                for(I j=a[i].l;j!=i;j=a[j].l)\
    \ uncover(a[j].col);\n                path.pop_back();\n            }\n      \
    \      uncover(c);\n            return true;\n        }\n    };\n\npublic:\n \
    \   // Columns [0,primary) must occur exactly once; others at most once.\n   \
    \ // Every input row must include a primary column.\n    ExactCoverDLX(I columns,I\
    \ primary,const std::vector<std::vector<I>>& rows) {\n        if(primary>columns\
    \ || columns==std::numeric_limits<I>::max())\n            throw std::invalid_argument(\"\
    invalid exact cover column count\");\n        size_.resize(columns+1);\n     \
    \   link_.reserve(columns+1);\n        for(I c=0;c<=columns;++c) {\n         \
    \   const auto l=c<=primary?(c?c-1:primary):c;\n            const auto r=c<primary?c+1:(c==primary?0:c);\n\
    \            link_.push_back({l,r,c,c,c,0});\n        }\n        std::vector<I>\
    \ prev(columns,std::numeric_limits<I>::max());\n        for(I i=0;i<rows.size();++i)\
    \ {\n            bool required=false;\n            const auto first=link_.size();\n\
    \            for(auto j:rows[i]) {\n                if(j>=columns || prev[j]==i)\
    \ throw std::invalid_argument(\"invalid exact cover row\");\n                prev[j]=i;\n\
    \                required|=j<primary;\n                const auto c=j+1,k=link_.size(),u=link_[c].u;\n\
    \                link_.push_back({k,k,u,c,c,i});\n                link_[u].d=k;\
    \ link_[c].u=k; ++size_[c];\n                if(k!=first) {\n                \
    \    const auto tail=link_[first].l;\n                    link_[tail].r=k; link_[first].l=k;\n\
    \                    link_[k].l=tail; link_[k].r=first;\n                }\n \
    \           }\n            if(!required) throw std::invalid_argument(\"exact cover\
    \ row without primary column\");\n        }\n    }\n\n    // Visit receives a\
    \ transient span of row IDs, returning false to stop enumeration.\n    template<class\
    \ Visit>\n    bool enumerate(Visit&& visit) const {\n        Search s{link_,size_,{}};\n\
    \        return s.dfs(visit);\n    }\n\n    std::optional<std::vector<I>> first_solution()\
    \ const {\n        std::optional<std::vector<I>> ans;\n        enumerate([&](std::span<const\
    \ I> ids){ ans.emplace(ids.begin(),ids.end()); return false; });\n        return\
    \ ans;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ExactCoverDLX.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/ExactCoverDLX.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass ExactCoverDLX\
    \ {\n    using I=std::size_t;\n    struct Link { I l,r,u,d,col,row; };\n    std::vector<Link>\
    \ link_;\n    std::vector<I> size_;\n\n    struct Search {\n        std::vector<Link>\
    \ a;\n        std::vector<I> size, path;\n\n        void cover(I c) {\n      \
    \      a[a[c].l].r=a[c].r; a[a[c].r].l=a[c].l;\n            for(I i=a[c].d;i!=c;i=a[i].d)\n\
    \                for(I j=a[i].r;j!=i;j=a[j].r) {\n                    a[a[j].u].d=a[j].d;\
    \ a[a[j].d].u=a[j].u;\n                    --size[a[j].col];\n               \
    \ }\n        }\n\n        void uncover(I c) {\n            for(I i=a[c].u;i!=c;i=a[i].u)\n\
    \                for(I j=a[i].l;j!=i;j=a[j].l) {\n                    a[a[j].u].d=j;\
    \ a[a[j].d].u=j;\n                    ++size[a[j].col];\n                }\n \
    \           a[a[c].l].r=c; a[a[c].r].l=c;\n        }\n\n        template<class\
    \ Visit>\n        bool dfs(Visit& visit) {\n            if(!a[0].r) return visit(std::span<const\
    \ I>(path));\n            auto c=a[0].r;\n            for(auto j=a[c].r;j;j=a[j].r)\
    \ if(size[j]<size[c]) c=j;\n            if(!size[c]) return true;\n          \
    \  cover(c);\n            for(I i=a[c].d;i!=c;i=a[i].d) {\n                path.push_back(a[i].row);\n\
    \                for(I j=a[i].r;j!=i;j=a[j].r) cover(a[j].col);\n            \
    \    if(!dfs(visit)) return false;\n                for(I j=a[i].l;j!=i;j=a[j].l)\
    \ uncover(a[j].col);\n                path.pop_back();\n            }\n      \
    \      uncover(c);\n            return true;\n        }\n    };\n\npublic:\n \
    \   // Columns [0,primary) must occur exactly once; others at most once.\n   \
    \ // Every input row must include a primary column.\n    ExactCoverDLX(I columns,I\
    \ primary,const std::vector<std::vector<I>>& rows) {\n        if(primary>columns\
    \ || columns==std::numeric_limits<I>::max())\n            throw std::invalid_argument(\"\
    invalid exact cover column count\");\n        size_.resize(columns+1);\n     \
    \   link_.reserve(columns+1);\n        for(I c=0;c<=columns;++c) {\n         \
    \   const auto l=c<=primary?(c?c-1:primary):c;\n            const auto r=c<primary?c+1:(c==primary?0:c);\n\
    \            link_.push_back({l,r,c,c,c,0});\n        }\n        std::vector<I>\
    \ prev(columns,std::numeric_limits<I>::max());\n        for(I i=0;i<rows.size();++i)\
    \ {\n            bool required=false;\n            const auto first=link_.size();\n\
    \            for(auto j:rows[i]) {\n                if(j>=columns || prev[j]==i)\
    \ throw std::invalid_argument(\"invalid exact cover row\");\n                prev[j]=i;\n\
    \                required|=j<primary;\n                const auto c=j+1,k=link_.size(),u=link_[c].u;\n\
    \                link_.push_back({k,k,u,c,c,i});\n                link_[u].d=k;\
    \ link_[c].u=k; ++size_[c];\n                if(k!=first) {\n                \
    \    const auto tail=link_[first].l;\n                    link_[tail].r=k; link_[first].l=k;\n\
    \                    link_[k].l=tail; link_[k].r=first;\n                }\n \
    \           }\n            if(!required) throw std::invalid_argument(\"exact cover\
    \ row without primary column\");\n        }\n    }\n\n    // Visit receives a\
    \ transient span of row IDs, returning false to stop enumeration.\n    template<class\
    \ Visit>\n    bool enumerate(Visit&& visit) const {\n        Search s{link_,size_,{}};\n\
    \        return s.dfs(visit);\n    }\n\n    std::optional<std::vector<I>> first_solution()\
    \ const {\n        std::optional<std::vector<I>> ans;\n        enumerate([&](std::span<const\
    \ I> ids){ ans.emplace(ids.begin(),ids.end()); return false; });\n        return\
    \ ans;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/ExactCoverDLX.hpp
  requiredBy:
  - tests/daily_dyadic_field_and_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/ExactCoverDLX.hpp
layout: document
title: "\u5B8C\u5168\u88AB\u8986\u306E\u5FA9\u5143\u3068\u5217\u6319"
---

## 問題

列の部分集合を表す行が与えられる。必須列を各 1 回、任意列を高々 1 回含む行集合を求める。

## API

`ExactCoverDLX(columns,primary,rows), first_solution(), enumerate(visit)`

列番号は 0 始まり。先頭 `primary` 列は必須、残りは任意。各行は重複のない列番号を持ち、少なくとも必須列を一つ含む。
列番号の範囲外、重複、必須列なしの行、または `primary > columns` は `std::invalid_argument`。
必須列数0を指定できるのは行がない場合で、そのときは空の選択が1解。
`first_solution()` は入力順に0から付けた行番号で解を一つ返し、解なしなら `nullopt`。
`enumerate(visit)` の引数は一時的な行番号の span。呼び出し後に保持する場合はコピーする。コールバックが偽を返すと列挙を中止し、関数も偽を返す。
解がない場合を含め、打ち切らずに探索を完了した場合は真。毎回内部状態をコピーするので同じインスタンスで再実行できる。
\(N\) は列数＋行に含まれる列の総数＋1、\(S\) は訪れた探索状態の個数。解の列挙順は未規定。最悪で指数時間となり、再帰の深さは必須列数以下。

## 計算量

構築・領域は $O(N)$。探索は内部状態のコピーに $O(N)$、訪問状態ごとに最大 $O(N)$ とコールバックの時間。

## 使用例

~~~cpp
#include "daily/optimization/ExactCoverDLX.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::ExactCoverDLX x(3,2,{ {0,2},{1,2},{1} });
    const std::vector<std::size_t> expected{0,2};
    assert(x.first_solution().value()==expected);
}
~~~
