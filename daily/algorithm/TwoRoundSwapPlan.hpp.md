---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_two_round_swap_plan.cpp
    title: tests/daily_two_round_swap_plan.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoundSwapPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRoundSwapPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoRoundSwapPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoundSwapPlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TwoRoundSwapPlan {\n   \
    \ std::array<std::vector<std::pair<int,int>>,2> rounds;\n    std::size_t count()\
    \ const { return rounds[0].size()+rounds[1].size(); }\n};\n\n// Apply a subset\
    \ of first, then a subset of second; each pass is a matching.\n// Return the fewest\
    \ selected unit-cost swaps. Values need equality only.\ntemplate<class Seq>\n\
    std::optional<TwoRoundSwapPlan> two_round_swap_plan(const Seq& p, const Seq& q,\n\
    \    std::span<const std::pair<int,int>> first,std::span<const std::pair<int,int>>\
    \ second) {\n    using S = std::size_t;\n    if (p.size()!=q.size()) return std::nullopt;\n\
    \    if (p.size()>static_cast<S>(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"too many swap positions\");\n    const int n=static_cast<int>(p.size());\n\
    \    constexpr S none=std::numeric_limits<S>::max();\n    struct Group { int round,\
    \ a,b; };\n    std::vector<Group> g;\n    std::array<std::vector<S>,2> at{std::vector<S>(n,none),std::vector<S>(n,none)};\n\
    \    for (int t=0; t<2; ++t) {\n        auto group=[&](int a,int b) { at[t][a]=at[t][b]=g.size();\
    \ g.push_back({t,a,b}); };\n        for (auto [a,b] : t?second:first) {\n    \
    \        if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range(\"swap endpoint\"\
    );\n            if (at[t][a]!=none || at[t][b]!=none) throw std::invalid_argument(\"\
    not a matching\");\n            group(a,b);\n        }\n        for (int i=0;i<n;++i)\
    \ if (at[t][i]==none) group(i,i);\n    }\n    // Each position is an edge between\
    \ its two groups. Non-singleton groups\n    // have degree 2, singleton groups\
    \ degree 1. Parallel edges form 2-cycles.\n    auto partner=[&](int t,int i){const\
    \ auto& v=g[at[t][i]]; return i==v.a?v.b:v.a;};\n    auto compatible=[&](int pos,int\
    \ t,int left,int right){\n        if (t) std::swap(left,right);\n        return\
    \ p[left?partner(0,pos):pos] == q[right?partner(1,pos):pos];\n    };\n    std::vector<bool>\
    \ done(g.size());\n    std::vector<S> nodes;\n    std::vector<int> edges;\n  \
    \  std::vector<std::array<unsigned char,2>> trace;\n    std::vector<unsigned char>\
    \ chosen;\n    const S inf=static_cast<S>(n)+1;\n    TwoRoundSwapPlan result;\n\
    \    auto component=[&](S start) {\n        nodes.clear(); edges.clear();\n  \
    \      S v=start; int prev=-1; bool cycle=false;\n        while (true) {\n   \
    \         nodes.push_back(v); done[v]=true;\n            const auto [t,a,b]=g[v];\n\
    \            const int i = a!=prev?a:(b!=prev?b:-1);\n            if (i<0) break;\n\
    \            edges.push_back(i); v=at[1-t][i]; prev=i;\n            if (v==start)\
    \ {cycle=true;break;}\n        }\n        const S m=nodes.size(); trace.resize(m);\
    \ chosen.resize(m);\n        S best=inf;\n        for (int seed=0; seed<=int(g[start].a!=g[start].b);\
    \ ++seed) {\n            std::array<S,2> dp{inf,inf}; dp[seed]=static_cast<S>(seed);\n\
    \            for (S j=1;j<m;++j) {\n                std::array<S,2> next{inf,inf};\n\
    \                const auto& now=g[nodes[j]];\n                for (int x=0;x<2;++x)\
    \ if (dp[x]<inf)\n                    for (int y=0;y<=int(now.a!=now.b);++y)\n\
    \                        if (dp[x]+y<next[y] && compatible(edges[j-1],g[nodes[j-1]].round,x,y))\
    \ {\n                            next[y]=dp[x]+y;trace[j][y]=static_cast<unsigned\
    \ char>(x);\n                        }\n                dp=next;\n           \
    \ }\n            for (int last=0;last<2;++last) if (dp[last]<best &&\n       \
    \          (!cycle || compatible(edges.back(),g[nodes.back()].round,last,seed)))\
    \ {\n                best=dp[last];chosen.back()=static_cast<unsigned char>(last);\n\
    \                for (S j=m-1;j>0;--j) chosen[j-1]=trace[j][chosen[j]];\n    \
    \        }\n        }\n        if (best==inf) return false;\n        for (S j=0;j<m;++j)\
    \ if (chosen[j]) {\n            const auto [t,a,b]=g[nodes[j]]; result.rounds[t].emplace_back(a,b);\n\
    \        }\n        return true;\n    };\n    for (S v=0;v<g.size();++v) if (g[v].a==g[v].b\
    \ && !done[v] && !component(v))\n        return std::nullopt;\n    for (S v=0;v<g.size();++v)\
    \ if (!done[v] && !component(v)) return std::nullopt;\n    return result;\n}\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRoundSwapPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoundSwapPlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TwoRoundSwapPlan {\n   \
    \ std::array<std::vector<std::pair<int,int>>,2> rounds;\n    std::size_t count()\
    \ const { return rounds[0].size()+rounds[1].size(); }\n};\n\n// Apply a subset\
    \ of first, then a subset of second; each pass is a matching.\n// Return the fewest\
    \ selected unit-cost swaps. Values need equality only.\ntemplate<class Seq>\n\
    std::optional<TwoRoundSwapPlan> two_round_swap_plan(const Seq& p, const Seq& q,\n\
    \    std::span<const std::pair<int,int>> first,std::span<const std::pair<int,int>>\
    \ second) {\n    using S = std::size_t;\n    if (p.size()!=q.size()) return std::nullopt;\n\
    \    if (p.size()>static_cast<S>(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"too many swap positions\");\n    const int n=static_cast<int>(p.size());\n\
    \    constexpr S none=std::numeric_limits<S>::max();\n    struct Group { int round,\
    \ a,b; };\n    std::vector<Group> g;\n    std::array<std::vector<S>,2> at{std::vector<S>(n,none),std::vector<S>(n,none)};\n\
    \    for (int t=0; t<2; ++t) {\n        auto group=[&](int a,int b) { at[t][a]=at[t][b]=g.size();\
    \ g.push_back({t,a,b}); };\n        for (auto [a,b] : t?second:first) {\n    \
    \        if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range(\"swap endpoint\"\
    );\n            if (at[t][a]!=none || at[t][b]!=none) throw std::invalid_argument(\"\
    not a matching\");\n            group(a,b);\n        }\n        for (int i=0;i<n;++i)\
    \ if (at[t][i]==none) group(i,i);\n    }\n    // Each position is an edge between\
    \ its two groups. Non-singleton groups\n    // have degree 2, singleton groups\
    \ degree 1. Parallel edges form 2-cycles.\n    auto partner=[&](int t,int i){const\
    \ auto& v=g[at[t][i]]; return i==v.a?v.b:v.a;};\n    auto compatible=[&](int pos,int\
    \ t,int left,int right){\n        if (t) std::swap(left,right);\n        return\
    \ p[left?partner(0,pos):pos] == q[right?partner(1,pos):pos];\n    };\n    std::vector<bool>\
    \ done(g.size());\n    std::vector<S> nodes;\n    std::vector<int> edges;\n  \
    \  std::vector<std::array<unsigned char,2>> trace;\n    std::vector<unsigned char>\
    \ chosen;\n    const S inf=static_cast<S>(n)+1;\n    TwoRoundSwapPlan result;\n\
    \    auto component=[&](S start) {\n        nodes.clear(); edges.clear();\n  \
    \      S v=start; int prev=-1; bool cycle=false;\n        while (true) {\n   \
    \         nodes.push_back(v); done[v]=true;\n            const auto [t,a,b]=g[v];\n\
    \            const int i = a!=prev?a:(b!=prev?b:-1);\n            if (i<0) break;\n\
    \            edges.push_back(i); v=at[1-t][i]; prev=i;\n            if (v==start)\
    \ {cycle=true;break;}\n        }\n        const S m=nodes.size(); trace.resize(m);\
    \ chosen.resize(m);\n        S best=inf;\n        for (int seed=0; seed<=int(g[start].a!=g[start].b);\
    \ ++seed) {\n            std::array<S,2> dp{inf,inf}; dp[seed]=static_cast<S>(seed);\n\
    \            for (S j=1;j<m;++j) {\n                std::array<S,2> next{inf,inf};\n\
    \                const auto& now=g[nodes[j]];\n                for (int x=0;x<2;++x)\
    \ if (dp[x]<inf)\n                    for (int y=0;y<=int(now.a!=now.b);++y)\n\
    \                        if (dp[x]+y<next[y] && compatible(edges[j-1],g[nodes[j-1]].round,x,y))\
    \ {\n                            next[y]=dp[x]+y;trace[j][y]=static_cast<unsigned\
    \ char>(x);\n                        }\n                dp=next;\n           \
    \ }\n            for (int last=0;last<2;++last) if (dp[last]<best &&\n       \
    \          (!cycle || compatible(edges.back(),g[nodes.back()].round,last,seed)))\
    \ {\n                best=dp[last];chosen.back()=static_cast<unsigned char>(last);\n\
    \                for (S j=m-1;j>0;--j) chosen[j-1]=trace[j][chosen[j]];\n    \
    \        }\n        }\n        if (best==inf) return false;\n        for (S j=0;j<m;++j)\
    \ if (chosen[j]) {\n            const auto [t,a,b]=g[nodes[j]]; result.rounds[t].emplace_back(a,b);\n\
    \        }\n        return true;\n    };\n    for (S v=0;v<g.size();++v) if (g[v].a==g[v].b\
    \ && !done[v] && !component(v))\n        return std::nullopt;\n    for (S v=0;v<g.size();++v)\
    \ if (!done[v] && !component(v)) return std::nullopt;\n    return result;\n}\n\
    \n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoRoundSwapPlan.hpp
  requiredBy:
  - tests/daily_two_round_swap_plan.cpp
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoRoundSwapPlan.hpp
layout: document
title: "2 \u6BB5\u306E\u72EC\u7ACB\u306A\u30DA\u30A2\u4EA4\u63DB\u3067\u5217\u3092\
  \u5909\u63DB\u3059\u308B\u6700\u77ED\u624B\u9806"
---

## 問題

列 $P,Q$ と、2 段分の交換候補 $M_1,M_2$ が与えられる。各段の候補は**同じ添字を共有しない**。まず $M_1$ の任意の部分集合を実行し、次に $M_2$ の任意の部分集合を実行する。$P$ を $Q$ にできるか判定し、可能なら合計交換回数が最小の手順を求める。

- 値の重複を許す。同じ添字対が両方の段に現れてもよい。
- 段を逆にしてはならない。例えば $abc\to bca$ は、第 1 段に $(0,1)$、第 2 段に $(1,2)$ があれば可能だが、2 段の順を逆にすると不可能。

## API

`eez::daily::two_round_swap_plan(p,q,first,second)` は `optional<TwoRoundSwapPlan>` を返す。`p,q` は同じ型の列で、値には等値比較のみを使う。`first,second` は 0 始まり添字対 `(int,int)` の列。

| 結果 | 意味 |
|---|---|
| `nullopt` | 長さが異なるか、許可された 2 段では変換不能 |
| `rounds[0], rounds[1]` | 各段で実行する添字対。**段内**の順序は任意 |
| `count()` | 合計交換回数の最小値 |

各段で添字が 2 つ以上の候補に含まれれば `invalid_argument`、端点が範囲外なら `out_of_range`。自己交換 $(i,i)$ は他候補と同じくその段の添字 $i$ を占めるが、何も変わらないので解には選ばない。列長は `int` に収まるものとする。各操作のコストは 1 で、重み付き最小化ではない。

~~~cpp
#include "daily/algorithm/TwoRoundSwapPlan.hpp"
#include <cassert>
#include <string>
int main() {
    using eez::daily::two_round_swap_plan;
    std::string p="abc", q="bca";
    std::vector<std::pair<int,int>> a{std::pair{0,1}}, b{std::pair{1,2}};
    auto plan=two_round_swap_plan(p,q,a,b);
    assert(plan && plan->count()==2);
    assert(!two_round_swap_plan(p,q,b,a));
    for (const auto& stage:plan->rounds)
        for (auto [u,v]:stage) std::swap(p[u],p[v]);
    assert(p==q);
}
~~~

## 原理

各段で「交換候補 1 組」を 1 グループ、候補に含まれない位置を単独グループとする。グループの選択は 0（そのまま）または 1（交換）で、単独グループは 0 に固定する。

各添字 $i$ について、中間列の $i$ 番目の値は、第 1 段を $P$ に適用しても、第 2 段を $Q$ に逆適用しても同じでなければならない。交換は自分自身が逆操作なので、対応する 2 グループの選択から、値の等否だけで判定できる。全添字でこの条件を満たせば十分でもある。

2 つの段を左右に分け、添字 $i$ を、その添字を含む左右グループ間の辺とする。各グループの次数は 1 または 2。従って成分は道または閉路（平行辺 2 本の閉路も含む）になる。道順に「直前の選択」を状態とする 2 状態 DP で、各辺の制約を満たしつつ選択 1 の総数を最小化する。閉路では最初の選択を 2 通りに固定して終端の整合も調べる。成分ごとの最適手順を合わせると全体の最適解になる。

## 計算量

列長を $N$ とすると時間・空間ともに $O(N)$。各段の候補は重複しないため高々 $N$ 個。値の等値比較を定数時間とする。
