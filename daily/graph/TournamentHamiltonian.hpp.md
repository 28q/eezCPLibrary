---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/Tournament.hpp
    title: "\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306E\u8FBA\u64CD\u4F5C\u30FB\u5F37\
      \u9023\u7D50\u6210\u5206\u30FB\u5230\u9054\u5224\u5B9A"
  - icon: ':warning:'
    path: tests/daily_graph_games_and_forests.cpp
    title: tests/daily_graph_games_and_forests.cpp
  - icon: ':warning:'
    path: tests/tournament.cpp
    title: tests/tournament.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/TournamentHamiltonian.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/TournamentHamiltonian.hpp
  bundledCode: "#line 2 \"daily/graph/TournamentHamiltonian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TournamentHamiltonian.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// beats(a,b) represents one orientation\
    \ for each distinct unordered pair.\ntemplate<class Beats>\nstd::vector<int> tournament_hamiltonian_path(int\
    \ n,Beats beats) {\n    if (n<0) throw std::invalid_argument(\"negative tournament\
    \ size\");\n    std::vector<int> path;\n    path.reserve(n);\n    for (int v=0;v<n;++v)\
    \ {\n        std::size_t lo=0,hi=path.size();\n        while (lo<hi) {\n     \
    \       const auto mid=lo+(hi-lo)/2;\n            if (beats(path[mid],v)) lo=mid+1;\
    \ else hi=mid;\n        }\n        path.insert(path.begin()+lo,v);\n    }\n  \
    \  return path;\n}\n\ntemplate<class Beats>\nstd::optional<std::vector<int>> tournament_hamiltonian_cycle(int\
    \ n,Beats beats) {\n    const auto path=tournament_hamiltonian_path(n,[&](int\
    \ a,int b){return beats(a,b);});\n    if (n<3) return std::nullopt;\n    int end=n-1;\n\
    \    while (end>=2 && !beats(path[end],path.front())) --end;\n    if (end<2) return\
    \ std::nullopt;\n    std::vector<int> cycle(path.begin(),path.begin()+end+1),incoming(n);\n\
    \    std::vector<bool> inside(n);\n    for (int v:cycle) inside[v]=true;\n   \
    \ for (int v=0;v<n;++v) if (!inside[v])\n        for (int u:cycle) incoming[v]+=int(beats(u,v));\n\
    \    auto enter=[&](int u) {\n        inside[u]=true;\n        for (int v=0;v<n;++v)\
    \ if (!inside[v]) incoming[v]+=int(beats(u,v));\n    };\n    while (cycle.size()<path.size())\
    \ {\n        const auto len=cycle.size();\n        int mixed=-1;\n        std::vector<int>\
    \ above,below;\n        for (int v=0;v<n;++v) if (!inside[v]) {\n            if\
    \ (!incoming[v]) above.push_back(v);\n            else if (static_cast<std::size_t>(incoming[v])==len)\
    \ below.push_back(v);\n            else { mixed=v; break; }\n        }\n     \
    \   if (mixed!=-1) {\n            for (std::size_t i=0;i<len;++i) if (beats(cycle[i],mixed)\
    \ && beats(mixed,cycle[(i+1)%len])) {\n                cycle.insert(cycle.begin()+i+1,mixed);\
    \ enter(mixed); break;\n            }\n            continue;\n        }\n    \
    \    int a=-1,b=-1;\n        for (int x:below) {\n            for (int y:above)\
    \ if (beats(x,y)) { a=x;b=y; break; }\n            if (a!=-1) break;\n       \
    \ }\n        if (a==-1) return std::nullopt;\n        const std::array pair{a,b};\n\
    \        cycle.insert(cycle.begin()+1,pair.begin(),pair.end());\n        enter(a);\
    \ enter(b);\n    }\n    return cycle;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/TournamentHamiltonian.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/TournamentHamiltonian.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// beats(a,b) represents one orientation\
    \ for each distinct unordered pair.\ntemplate<class Beats>\nstd::vector<int> tournament_hamiltonian_path(int\
    \ n,Beats beats) {\n    if (n<0) throw std::invalid_argument(\"negative tournament\
    \ size\");\n    std::vector<int> path;\n    path.reserve(n);\n    for (int v=0;v<n;++v)\
    \ {\n        std::size_t lo=0,hi=path.size();\n        while (lo<hi) {\n     \
    \       const auto mid=lo+(hi-lo)/2;\n            if (beats(path[mid],v)) lo=mid+1;\
    \ else hi=mid;\n        }\n        path.insert(path.begin()+lo,v);\n    }\n  \
    \  return path;\n}\n\ntemplate<class Beats>\nstd::optional<std::vector<int>> tournament_hamiltonian_cycle(int\
    \ n,Beats beats) {\n    const auto path=tournament_hamiltonian_path(n,[&](int\
    \ a,int b){return beats(a,b);});\n    if (n<3) return std::nullopt;\n    int end=n-1;\n\
    \    while (end>=2 && !beats(path[end],path.front())) --end;\n    if (end<2) return\
    \ std::nullopt;\n    std::vector<int> cycle(path.begin(),path.begin()+end+1),incoming(n);\n\
    \    std::vector<bool> inside(n);\n    for (int v:cycle) inside[v]=true;\n   \
    \ for (int v=0;v<n;++v) if (!inside[v])\n        for (int u:cycle) incoming[v]+=int(beats(u,v));\n\
    \    auto enter=[&](int u) {\n        inside[u]=true;\n        for (int v=0;v<n;++v)\
    \ if (!inside[v]) incoming[v]+=int(beats(u,v));\n    };\n    while (cycle.size()<path.size())\
    \ {\n        const auto len=cycle.size();\n        int mixed=-1;\n        std::vector<int>\
    \ above,below;\n        for (int v=0;v<n;++v) if (!inside[v]) {\n            if\
    \ (!incoming[v]) above.push_back(v);\n            else if (static_cast<std::size_t>(incoming[v])==len)\
    \ below.push_back(v);\n            else { mixed=v; break; }\n        }\n     \
    \   if (mixed!=-1) {\n            for (std::size_t i=0;i<len;++i) if (beats(cycle[i],mixed)\
    \ && beats(mixed,cycle[(i+1)%len])) {\n                cycle.insert(cycle.begin()+i+1,mixed);\
    \ enter(mixed); break;\n            }\n            continue;\n        }\n    \
    \    int a=-1,b=-1;\n        for (int x:below) {\n            for (int y:above)\
    \ if (beats(x,y)) { a=x;b=y; break; }\n            if (a!=-1) break;\n       \
    \ }\n        if (a==-1) return std::nullopt;\n        const std::array pair{a,b};\n\
    \        cycle.insert(cycle.begin()+1,pair.begin(),pair.end());\n        enter(a);\
    \ enter(b);\n    }\n    return cycle;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/TournamentHamiltonian.hpp
  requiredBy:
  - tests/tournament.cpp
  - tests/daily_graph_games_and_forests.cpp
  - daily/graph/Tournament.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/TournamentHamiltonian.hpp
layout: document
title: "\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306E\u30CF\u30DF\u30EB\u30C8\u30F3\u8DEF\
  \u30FB\u9589\u8DEF"
---

異なる各二頂点間にちょうど一方向の辺を持つトーナメントに対し、全頂点を一度ずつ通る有向路や閉路を求める。

行列の保持や辺の反転、次数、強連結成分、到達判定も必要なら [Tournament](https://28q.github.io/eezCPLibrary/daily/graph/Tournament.hpp.html) を利用できる。このヘッダの自由関数は行列を保持せずに使用できる。

辺の向きは `beats(a,b)` が真のとき $a$ から $b$。異なる二頂点に対し `beats(a,b)` と `beats(b,a)` の一方だけが真であること。
推移律は不要です。トーナメントであることは入力側で保証し、コールごとに向きを変えないこと。比較ソートの比較器と異なり、推移律に基づく順序は仮定しない。`beats(v,v)` は呼ばない。

## 問題例

トーナメント（任意の異なる二頂点間に一方の向きの辺がある有向グラフ）のハミルトン路・閉路を求める。

## API

- `tournament_hamiltonian_path(n, beats)`: 頂点番号 $0$ から $N-1$ の全頂点を含む有向路を返します。$N=0$ では空列。
- `tournament_hamiltonian_cycle(n, beats)`: 存在時には最後から最初にも辺がある頂点列を返します。先頭を末尾に繰り返しません。$N\le2$ を含め、閉路がなければ `nullopt`。$N\ge3$ の場合、閉路が存在することとトーナメントの強連結性は同値。負の頂点数は両関数とも `std::invalid_argument`。

## 計算量

経路の時間は配列挿入込みで $O(N^2)$、辺の向きの照会は $O(N\log N)$。閉路の時間は最悪 $O(N^3)$、領域はともに $O(N)$。有向路では、挿入先の左隣が新頂点に勝ち、右隣は新頂点に負ける境界を二分探索する。既存経路全体で勝敗が単調である必要はない。閉路では、小さな閉路に外側の頂点を一個または二個ずつ挿入します。頂点数が $1$ 以下なら辺の向きを照会する必要はない。

```cpp
#include "daily/graph/TournamentHamiltonian.hpp"
int main() {
    auto beats=[](int a,int b){return (a+1)%3==b;};
    auto c=eez::daily::tournament_hamiltonian_cycle(3,beats);
    return !(c && c->size()==3 && beats(c->back(),c->front()));
}
```
