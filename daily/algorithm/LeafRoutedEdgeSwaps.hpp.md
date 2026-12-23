---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_leaf_routed_edge_swaps.cpp
    title: tests/daily_leaf_routed_edge_swaps.cpp
  - icon: ':warning:'
    path: verification/abc233f_leaf_routing.cpp
    title: verification/abc233f_leaf_routing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeafRoutedEdgeSwaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafRoutedEdgeSwaps.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeafRoutedEdgeSwaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeafRoutedEdgeSwaps.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 7 \"daily/algorithm/LeafRoutedEdgeSwaps.hpp\"\
    \n#include <map>\n#include <numeric>\n#include <optional>\n#include <span>\n#line\
    \ 14 \"daily/algorithm/LeafRoutedEdgeSwaps.hpp\"\n\nnamespace eez::daily {\n\n\
    // A capped-length witness for undirected edge swaps. Distinct occurrences of\n\
    // the same value are eligible; the chosen schedule is not necessarily shortest.\n\
    class LeafRoutedEdgeSwaps {\n    using S=std::size_t;using U=std::uint64_t;\n\
    \    std::vector<int> parent_,depth_;\n    std::vector<S> edge_;\n    std::vector<std::pair<int,int>>\
    \ routes_; // one tree path per fixed leaf\n    U count_=0,bound_=0;\n    LeafRoutedEdgeSwaps()=default;\n\
    \n    // Call visit(child) for each successive edge (child,parent[child]) on a->b.\n\
    \    template<class F> void walk(int a,int b,std::vector<int>& tail,F visit) const\
    \ {\n        tail.clear();\n        while(depth_[a]>depth_[b]){visit(a);a=parent_[a];}\n\
    \        while(depth_[b]>depth_[a]){tail.push_back(b);b=parent_[b];}\n       \
    \ while(a!=b){visit(a);a=parent_[a];tail.push_back(b);b=parent_[b];}\n       \
    \ for(auto it=tail.rbegin();it!=tail.rend();++it)visit(*it);\n    }\npublic:\n\
    \    U count() const {return count_;}\n    U component_bound() const {return bound_;}\
    \ // sum s(s-1)/2 over components\n    // id is a zero-based index into the original\
    \ edge span, even for multigraphs.\n    template<class Emit> void for_each_edge(Emit\
    \ emit) const {\n        std::vector<int> tail;\n        for(auto [a,b]:routes_)\
    \ walk(a,b,tail,[&](int child){emit(edge_[child]);});\n    }\n\n    template<class\
    \ Seq> static std::optional<LeafRoutedEdgeSwaps> build(\n        const Seq& p,const\
    \ Seq& q,std::span<const std::pair<int,int>> edges) {\n        if(p.size()!=q.size())return\
    \ std::nullopt;\n        if(p.size()>static_cast<S>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many swap positions\");\n        const\
    \ int n=static_cast<int>(p.size());\n        UnionFind uf(static_cast<std::uint32_t>(n));\n\
    \        std::vector<std::vector<std::pair<int,S>>> tree(n);\n        for(S id=0;id<edges.size();++id){\n\
    \            const auto [a,b]=edges[id];\n            if(a<0 || a>=n || b<0 ||\
    \ b>=n)throw std::out_of_range(\"swap edge endpoint\");\n            if(uf.merge(a,b)){tree[a].emplace_back(b,id);tree[b].emplace_back(a,id);}\n\
    \        }\n\n        // Match target tokens inside each component without disturbing\
    \ correct\n        // positions just to choose another equal-valued occurrence.\n\
    \        using Key=std::pair<int,typename Seq::value_type>;\n        std::map<Key,std::vector<int>>\
    \ spare;\n        std::vector<int> target(n);\n        for(int i=0;i<n;++i)if(p[i]!=q[i])spare[{uf.leader(i),p[i]}].push_back(i);\n\
    \        for(int i=0;i<n;++i){\n            if(p[i]==q[i]){target[i]=i;continue;}\n\
    \            auto it=spare.find({uf.leader(i),q[i]});\n            if(it==spare.end()\
    \ || it->second.empty())return std::nullopt;\n            target[i]=it->second.back();it->second.pop_back();\n\
    \        }\n\n        LeafRoutedEdgeSwaps out;\n        out.parent_.assign(n,-2);out.depth_.resize(n);out.edge_.resize(n);\n\
    \        std::vector<int> order;order.reserve(n);\n        for(int root=0;root<n;++root)if(out.parent_[root]==-2){\n\
    \            const S begin=order.size();\n            order.push_back(root);out.parent_[root]=-1;\n\
    \            for(S j=begin;j<order.size();++j){\n                const int a=order[j];\n\
    \                for(auto [b,id]:tree[a])if(b!=out.parent_[a]){\n            \
    \        out.parent_[b]=a;out.depth_[b]=out.depth_[a]+1;out.edge_[b]=id;\n   \
    \                 order.push_back(b);\n                }\n            }\n    \
    \        const U s=order.size()-begin;out.bound_+=s*(s-1)/2;\n        }\n\n  \
    \      std::vector<int> at(n),where,tail;\n        std::iota(at.begin(),at.end(),0);where=at;\n\
    \        for(auto it=order.rbegin();it!=order.rend();++it){\n            const\
    \ int leaf=*it,src=where[target[leaf]];\n            if(src==leaf)continue;\n\
    \            // Positions visited earlier have been peeled. The path connecting\n\
    \            // two remaining positions stays in their remaining tree.\n     \
    \       out.routes_.emplace_back(src,leaf);\n            out.walk(src,leaf,tail,[&](int\
    \ a){\n                const int b=out.parent_[a];std::swap(at[a],at[b]);\n  \
    \              where[at[a]]=a;where[at[b]]=b;++out.count_;\n            });\n\
    \        }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafRoutedEdgeSwaps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeafRoutedEdgeSwaps.hpp.html\n\
    #include \"../data-structure/UnionFind.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// A capped-length witness for undirected edge swaps. Distinct\
    \ occurrences of\n// the same value are eligible; the chosen schedule is not necessarily\
    \ shortest.\nclass LeafRoutedEdgeSwaps {\n    using S=std::size_t;using U=std::uint64_t;\n\
    \    std::vector<int> parent_,depth_;\n    std::vector<S> edge_;\n    std::vector<std::pair<int,int>>\
    \ routes_; // one tree path per fixed leaf\n    U count_=0,bound_=0;\n    LeafRoutedEdgeSwaps()=default;\n\
    \n    // Call visit(child) for each successive edge (child,parent[child]) on a->b.\n\
    \    template<class F> void walk(int a,int b,std::vector<int>& tail,F visit) const\
    \ {\n        tail.clear();\n        while(depth_[a]>depth_[b]){visit(a);a=parent_[a];}\n\
    \        while(depth_[b]>depth_[a]){tail.push_back(b);b=parent_[b];}\n       \
    \ while(a!=b){visit(a);a=parent_[a];tail.push_back(b);b=parent_[b];}\n       \
    \ for(auto it=tail.rbegin();it!=tail.rend();++it)visit(*it);\n    }\npublic:\n\
    \    U count() const {return count_;}\n    U component_bound() const {return bound_;}\
    \ // sum s(s-1)/2 over components\n    // id is a zero-based index into the original\
    \ edge span, even for multigraphs.\n    template<class Emit> void for_each_edge(Emit\
    \ emit) const {\n        std::vector<int> tail;\n        for(auto [a,b]:routes_)\
    \ walk(a,b,tail,[&](int child){emit(edge_[child]);});\n    }\n\n    template<class\
    \ Seq> static std::optional<LeafRoutedEdgeSwaps> build(\n        const Seq& p,const\
    \ Seq& q,std::span<const std::pair<int,int>> edges) {\n        if(p.size()!=q.size())return\
    \ std::nullopt;\n        if(p.size()>static_cast<S>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many swap positions\");\n        const\
    \ int n=static_cast<int>(p.size());\n        UnionFind uf(static_cast<std::uint32_t>(n));\n\
    \        std::vector<std::vector<std::pair<int,S>>> tree(n);\n        for(S id=0;id<edges.size();++id){\n\
    \            const auto [a,b]=edges[id];\n            if(a<0 || a>=n || b<0 ||\
    \ b>=n)throw std::out_of_range(\"swap edge endpoint\");\n            if(uf.merge(a,b)){tree[a].emplace_back(b,id);tree[b].emplace_back(a,id);}\n\
    \        }\n\n        // Match target tokens inside each component without disturbing\
    \ correct\n        // positions just to choose another equal-valued occurrence.\n\
    \        using Key=std::pair<int,typename Seq::value_type>;\n        std::map<Key,std::vector<int>>\
    \ spare;\n        std::vector<int> target(n);\n        for(int i=0;i<n;++i)if(p[i]!=q[i])spare[{uf.leader(i),p[i]}].push_back(i);\n\
    \        for(int i=0;i<n;++i){\n            if(p[i]==q[i]){target[i]=i;continue;}\n\
    \            auto it=spare.find({uf.leader(i),q[i]});\n            if(it==spare.end()\
    \ || it->second.empty())return std::nullopt;\n            target[i]=it->second.back();it->second.pop_back();\n\
    \        }\n\n        LeafRoutedEdgeSwaps out;\n        out.parent_.assign(n,-2);out.depth_.resize(n);out.edge_.resize(n);\n\
    \        std::vector<int> order;order.reserve(n);\n        for(int root=0;root<n;++root)if(out.parent_[root]==-2){\n\
    \            const S begin=order.size();\n            order.push_back(root);out.parent_[root]=-1;\n\
    \            for(S j=begin;j<order.size();++j){\n                const int a=order[j];\n\
    \                for(auto [b,id]:tree[a])if(b!=out.parent_[a]){\n            \
    \        out.parent_[b]=a;out.depth_[b]=out.depth_[a]+1;out.edge_[b]=id;\n   \
    \                 order.push_back(b);\n                }\n            }\n    \
    \        const U s=order.size()-begin;out.bound_+=s*(s-1)/2;\n        }\n\n  \
    \      std::vector<int> at(n),where,tail;\n        std::iota(at.begin(),at.end(),0);where=at;\n\
    \        for(auto it=order.rbegin();it!=order.rend();++it){\n            const\
    \ int leaf=*it,src=where[target[leaf]];\n            if(src==leaf)continue;\n\
    \            // Positions visited earlier have been peeled. The path connecting\n\
    \            // two remaining positions stays in their remaining tree.\n     \
    \       out.routes_.emplace_back(src,leaf);\n            out.walk(src,leaf,tail,[&](int\
    \ a){\n                const int b=out.parent_[a];std::swap(at[a],at[b]);\n  \
    \              where[at[a]]=a;where[at[b]]=b;++out.count_;\n            });\n\
    \        }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/LeafRoutedEdgeSwaps.hpp
  requiredBy:
  - tests/daily_leaf_routed_edge_swaps.cpp
  - verification/abc233f_leaf_routing.cpp
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeafRoutedEdgeSwaps.hpp
layout: document
title: "\u8FBA\u4EA4\u63DB\u306B\u3088\u308B\u5217\u306E\u4E26\u3079\u66FF\u3048\uFF08\
  \u51FA\u529B\u56DE\u6570\u306E\u4E0A\u9650\u3092\u4FDD\u8A3C\uFF09"
---

## 問題

列 $P,Q$ と無向グラフが与えられる。1 回で入力辺の両端にある値を交換できる。$P$ を $Q$ にできるか判定し、可能なら**交換回数の上限を保証**した入力辺番号の列を返す。値の重複、非連結グラフ、平行辺、自己ループを許す。

成分の頂点数を $s_1,\ldots,s_c$ とすると、構成する交換回数 $K$ は次を満たす。

$$
K \le \sum_{j=1}^c \frac{s_j(s_j-1)}{2}.
$$

これは**常に満たす上限**で、個々の入力の最小回数ではない。例えば長さ $N$ の道で逆順を直すと右辺の $N(N-1)/2$ 回が実際に必要。

## API

- `LeafRoutedEdgeSwaps::build(p,q,edges)` は `optional<LeafRoutedEdgeSwaps>`。異なる長さ、または連結成分のどれかで値ごとの個数が異なるなら `nullopt`。
- `plan.count()` は**実際に列挙する交換回数**。値は `uint64_t`。 `plan.component_bound()` は上式の成分ごとの和で、同じグラフなら目標列によらず同じ。
- `plan.for_each_edge(emit)` は実行順に `emit(id)` を呼ぶ。`id` は入力された `edges` の **0 始まり**の番号（`size_t`）。入力順の全域森の辺から選ぶので、平行辺があっても曖昧にならない。複数回、同じ順序で列挙できる。
- 位置は 0 始まりで `int` の範囲。等長入力で範囲外の辺端点は `out_of_range`。値はコピー可能で、等値比較と大小比較が整合すること。空列同士なら回数・上限ともに 0。

~~~cpp
#include "daily/algorithm/LeafRoutedEdgeSwaps.hpp"
#include <cassert>
int main() {
    using std::pair;
    std::vector<int> p{3,1,2,9}, q{1,2,3,9};
    std::vector<pair<int,int>> e{pair{2,1}, pair{0,1}};
    auto route=eez::daily::LeafRoutedEdgeSwaps::build(p,q,e);
    assert(route && route->component_bound()==3 && route->count()<=3);
    route->for_each_edge([&](std::size_t id) {
        auto [u,v]=e[id]; std::swap(p[u],p[v]);
    });
    assert(p==q);
}
~~~

## 仕組みと使い分け

成分内で同じ値の出現を 1 対 1 に対応させ、各頂点で欲しい「元の要素」を決める。入力辺から全域森を作り、葉を 1 個ずつ確定する。その葉で欲しい要素を現在位置から木上の道に沿って運び、葉を以後の操作から除く。確定済みの要素は再び要求されないため、目的の要素は必ず残った木にある。

残り $t$ 頂点から 1 個確定するのに必要な交換は高々 $t-1$ 回。成分ごとに足すと上式になる。構築中に元の要素の位置を更新しながら実手数を数え、確定した道の両端だけを保存する。全交換を配列に保存する必要はない。

[任意交換・無向辺交換の通常版](SwapRearrangement.hpp.html) は、長い手順を実行せずに回数を算出できる。一方、こちらは構築中に手順相当の時間を使う代わりに、常に上式を保証する。通常版を呼んで回数上限を超えたことは、不可能の証明にはならない。

## 計算量

頂点数 $N$、辺数 $M$、構成手順の長さ $K$ に対し、構築時間は $O(N\log N+M\alpha(N)+K)$、入力を除く必要空間は $O(N)$。値のコピー・比較を定数時間とする。回数・上限の取得は $O(1)$。全手順の列挙は $O(K)$ 時間、加えてコールバック $K$ 回分の処理時間。列挙の作業領域は最大 $O(N)$。

## 対応する問題

[AtCoder ABC233 F — Swap and Sort（公式）](https://atcoder.jp/contests/abc233/tasks/abc233_f) は $N\le1000$、交換上限 500,000 回で、要求するのは入力辺の 1 始まり番号。$Q$ を昇順として本 API を呼び、各 `id+1` を出力する。上界は最大でも 499,500 回。公式3サンプルと、自作の $N=1000$ の42入力で出力上限・辺番号・最終列をローカルチェッカーで確認した。オンラインジャッジへの提出・AC の記録ではない。
