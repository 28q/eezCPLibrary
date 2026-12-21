---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_incremental_reachability.cpp
    title: tests/daily_incremental_reachability.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/IncrementalReachability.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalReachability.hpp
  bundledCode: "#line 2 \"daily/graph/IncrementalReachability.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalReachability.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class IncrementalReachability {\n    using Word=std::uint64_t;\n    using Id=std::size_t;\n\
    \    int n_;\n    Id width_;\n    std::vector<Word> bits_;\n    std::vector<int>\
    \ counts_;\n    Word pairs_=0;\n\n    void check(int v) const {\n        if(v<0\
    \ || v>=n_) throw std::out_of_range(\"incremental reachability vertex\");\n  \
    \  }\n    static Word bit(int v) {return Word{1}<<(v%64);}\n    Word* row(int\
    \ v) {return bits_.data()+static_cast<Id>(v)*width_;}\n    const Word* row(int\
    \ v) const {return bits_.data()+static_cast<Id>(v)*width_;}\n    bool has(int\
    \ u,int v) const {return (row(u)[v/64]&bit(v))!=0;}\n\npublic:\n    explicit IncrementalReachability(int\
    \ n,std::span<const std::pair<int,int>> initial={})\n        :n_(n),width_(n>0?static_cast<Id>(n)/64+Id(n%64!=0):0)\
    \ {\n        if(n<0) throw std::invalid_argument(\"negative reachability size\"\
    );\n        if(width_ && static_cast<Id>(n)>bits_.max_size()/width_)\n       \
    \     throw std::length_error(\"reachability bit matrix\");\n        bits_.resize(static_cast<Id>(n)*width_);\n\
    \        counts_.resize(n);\n        for(int v=0;v<n;++v) row(v)[v/64]|=bit(v);\n\
    \        for(auto [u,v]:initial) {check(u);check(v);row(u)[v/64]|=bit(v);}\n \
    \       if(!initial.empty()) for(int v=0;v<n;++v) {\n            const Word* from=row(v);\n\
    \            for(int u=0;u<n;++u) if(u!=v && has(u,v)) {\n                Word*\
    \ to=row(u);\n                for(Id j=0;j<width_;++j) to[j]|=from[j];\n     \
    \       }\n        }\n        for(int v=0;v<n;++v) {\n            for(Id j=0;j<width_;++j)\
    \ counts_[v]+=std::popcount(row(v)[j]);\n            pairs_+=counts_[v];\n   \
    \     }\n    }\n\n    // Each new path uses u->v once between an old predecessor\
    \ of u and an old successor of v.\n    Word add_edge(int u,int v) {\n        check(u);check(v);\n\
    \        if(has(u,v)) return 0;\n        const Word* from=row(v);\n        Word\
    \ added=0;\n        for(int s=0;s<n_;++s) if(has(s,u)) {\n            Word* to=row(s);\n\
    \            int delta=0;\n            for(Id j=0;j<width_;++j) {\n          \
    \      delta+=std::popcount(from[j]&~to[j]);\n                to[j]|=from[j];\n\
    \            }\n            counts_[s]+=delta;added+=delta;\n        }\n     \
    \   pairs_+=added;\n        return added;\n    }\n\n    bool reachable(int u,int\
    \ v) const {check(u);check(v);return has(u,v);}\n    int reachable_count_from(int\
    \ u) const {check(u);return counts_[u];}\n    Word reachable_pairs() const {return\
    \ pairs_;}\n\n    std::vector<int> reachable_vertices(int u) const {\n       \
    \ check(u);\n        std::vector<int> out;\n        out.reserve(counts_[u]);\n\
    \        for(Id j=0;j<width_;++j) for(Word s=row(u)[j];s;s&=s-1)\n           \
    \ out.push_back(static_cast<int>(64*j+std::countr_zero(s)));\n        return out;\n\
    \    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalReachability.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/IncrementalReachability.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class IncrementalReachability {\n    using Word=std::uint64_t;\n    using Id=std::size_t;\n\
    \    int n_;\n    Id width_;\n    std::vector<Word> bits_;\n    std::vector<int>\
    \ counts_;\n    Word pairs_=0;\n\n    void check(int v) const {\n        if(v<0\
    \ || v>=n_) throw std::out_of_range(\"incremental reachability vertex\");\n  \
    \  }\n    static Word bit(int v) {return Word{1}<<(v%64);}\n    Word* row(int\
    \ v) {return bits_.data()+static_cast<Id>(v)*width_;}\n    const Word* row(int\
    \ v) const {return bits_.data()+static_cast<Id>(v)*width_;}\n    bool has(int\
    \ u,int v) const {return (row(u)[v/64]&bit(v))!=0;}\n\npublic:\n    explicit IncrementalReachability(int\
    \ n,std::span<const std::pair<int,int>> initial={})\n        :n_(n),width_(n>0?static_cast<Id>(n)/64+Id(n%64!=0):0)\
    \ {\n        if(n<0) throw std::invalid_argument(\"negative reachability size\"\
    );\n        if(width_ && static_cast<Id>(n)>bits_.max_size()/width_)\n       \
    \     throw std::length_error(\"reachability bit matrix\");\n        bits_.resize(static_cast<Id>(n)*width_);\n\
    \        counts_.resize(n);\n        for(int v=0;v<n;++v) row(v)[v/64]|=bit(v);\n\
    \        for(auto [u,v]:initial) {check(u);check(v);row(u)[v/64]|=bit(v);}\n \
    \       if(!initial.empty()) for(int v=0;v<n;++v) {\n            const Word* from=row(v);\n\
    \            for(int u=0;u<n;++u) if(u!=v && has(u,v)) {\n                Word*\
    \ to=row(u);\n                for(Id j=0;j<width_;++j) to[j]|=from[j];\n     \
    \       }\n        }\n        for(int v=0;v<n;++v) {\n            for(Id j=0;j<width_;++j)\
    \ counts_[v]+=std::popcount(row(v)[j]);\n            pairs_+=counts_[v];\n   \
    \     }\n    }\n\n    // Each new path uses u->v once between an old predecessor\
    \ of u and an old successor of v.\n    Word add_edge(int u,int v) {\n        check(u);check(v);\n\
    \        if(has(u,v)) return 0;\n        const Word* from=row(v);\n        Word\
    \ added=0;\n        for(int s=0;s<n_;++s) if(has(s,u)) {\n            Word* to=row(s);\n\
    \            int delta=0;\n            for(Id j=0;j<width_;++j) {\n          \
    \      delta+=std::popcount(from[j]&~to[j]);\n                to[j]|=from[j];\n\
    \            }\n            counts_[s]+=delta;added+=delta;\n        }\n     \
    \   pairs_+=added;\n        return added;\n    }\n\n    bool reachable(int u,int\
    \ v) const {check(u);check(v);return has(u,v);}\n    int reachable_count_from(int\
    \ u) const {check(u);return counts_[u];}\n    Word reachable_pairs() const {return\
    \ pairs_;}\n\n    std::vector<int> reachable_vertices(int u) const {\n       \
    \ check(u);\n        std::vector<int> out;\n        out.reserve(counts_[u]);\n\
    \        for(Id j=0;j<width_;++j) for(Word s=row(u)[j];s;s&=s-1)\n           \
    \ out.push_back(static_cast<int>(64*j+std::countr_zero(s)));\n        return out;\n\
    \    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/IncrementalReachability.hpp
  requiredBy:
  - tests/daily_incremental_reachability.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/IncrementalReachability.hpp
layout: document
title: "\u6709\u5411\u8FBA\u8FFD\u52A0\u3068\u30AA\u30F3\u30E9\u30A4\u30F3\u5230\u9054\
  \u53EF\u80FD\u6027 (IncrementalReachability)"
---

初期有向グラフと有向辺の追加列が与えられる。追加のたびに、任意の頂点対の到達可能性や、新しく到達可能になった頂点対の数を求める。

## 問題例

依存関係を一つずつ追加するとき、新たに間接依存へ入った組の数を求めながら、任意の二点間の到達を判定する。

## API

- `IncrementalReachability(n, initial = {})`: 頂点数と初期有向辺を渡す。長さ $0$ の道を含め、頂点は最初から自身へ到達できる。
- `add_edge(u,v)`: 有向辺を追加して、新たに到達可能になった順序付き対の数を `uint64_t` で返す。閉路・平行辺・自己ループを許す。追加前から到達可能なら、新しく到達可能になる対はなく差分は 0。初期辺と追加辺の実体は保持しません。
- `reachable(u,v)`、`reachable_count_from(u)`、`reachable_pairs()`: 到達判定、始点からの到達頂点数、全順序付き対の数。
- `reachable_vertices(u)`: 到達頂点の ID を昇順に返す。列挙や全対数には自分自身も含む。辺の削除・実経路の復元は対象外。

負の頂点数は std::invalid_argument、範囲外の頂点は std::out_of_range。空グラフの全対数は 0 で、有効な頂点照会・追加はない。

## 計算量

空からの構築 $O(NB)$、初期辺付き構築 $O(M+N^2 B)$、追加 $O(N+PB)$、到達・個数クエリ $O(1)$、列挙 $O(B+L)$、領域 $O(NB)$。
$N$ は頂点数、$M$ は初期辺数、$B=\lceil N/64\rceil$、$P$ は追加前に追加辺の始点へ到達できた頂点数、$L$ は列挙の出力長です。初期辺列を渡しても空なら、全点対の推移閉包のループを省きます。すでに到達可能な辺の追加は $O(1)$。到達行列を保持するため、中規模頂点数向けです。 C++20、AVX2 不要です。

追加辺の始点に既に到達できた頂点のビット列に、追加辺の終点が既に到達できた頂点のビット列を OR する。新しい単純路は追加辺を高々一度通る。

```cpp
#include "daily/graph/IncrementalReachability.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    IncrementalReachability graph(4);
    assert(graph.add_edge(0, 1) == 1);
    assert(graph.add_edge(1, 2) == 2);
    assert(graph.reachable(0, 2) && graph.reachable_count_from(0) == 3);
}
```
