---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/left_neighbor_copy_plan.cpp
    title: benchmarks/left_neighbor_copy_plan.cpp
  - icon: ':warning:'
    path: tests/daily_left_neighbor_copy_plan.cpp
    title: tests/daily_left_neighbor_copy_plan.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeftNeighborCopyPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftNeighborCopyPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeftNeighborCopyPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftNeighborCopyPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// One operation writes a[i] =\
    \ a[i-1] for 1 <= i < N. A sweep copies\n// left-to-right to destinations source+1,...,last,\
    \ at unit cost per write.\nstruct LeftNeighborCopyPlan {\n    struct Sweep { std::size_t\
    \ source, last; };\n    std::uint64_t count=0;\n    std::vector<Sweep> sweeps;\
    \ // execution order, sources strictly decreasing\n    template<class Visit>\n\
    \    void for_each_copy(Visit visit) const {\n        for(auto [source,last]:sweeps)\n\
    \            for(auto i=source;i<last;) visit(++i);\n    }\n};\n\nnamespace left_neighbor_copy_detail\
    \ {\ntemplate<class Seq,class Eq,class Emit>\nbool scan(const Seq& p,const Seq&\
    \ q,Eq& eq,Emit emit) {\n    using S=std::size_t;\n    const S n=p.size();if(n!=q.size())return\
    \ false;\n    S upper=n,active=n,right=0; // upper is an exclusive bound on candidate\
    \ origins\n    for(S w=n;w;--w) {\n        upper=std::min(upper,w);\n        while(upper\
    \ && !eq(p[upper-1],q[w-1])) --upper;\n        if(!upper)return false;\n     \
    \   const S src=upper-1;\n        if(src!=active) {\n            if(active<right)emit(active,right);\n\
    \            active=src;right=w-1;\n        }\n    }\n    if(active<right)emit(active,right);\n\
    \    return true;\n}\ntemplate<bool Keep,class Seq,class Eq>\nstd::optional<LeftNeighborCopyPlan>\
    \ solve(const Seq& p,const Seq& q,Eq& eq) {\n    LeftNeighborCopyPlan plan;\n\
    \    bool overflow=false;\n    const bool feasible=scan(p,q,eq,[&](std::size_t\
    \ s,std::size_t r) {\n        const auto d=r-s;\n        if(d>std::numeric_limits<std::uint64_t>::max()-plan.count)\
    \ overflow=true;\n        else plan.count+=static_cast<std::uint64_t>(d);\n  \
    \      if constexpr(Keep) plan.sweeps.push_back({s,r});\n    });\n    if(!feasible)return\
    \ std::nullopt;\n    if(overflow)throw std::overflow_error(\"left-neighbor copy\
    \ count exceeds uint64\");\n    return plan;\n}\n} // namespace left_neighbor_copy_detail\n\
    \ntemplate<class Seq,class Eq=std::equal_to<>>\nbool left_neighbor_copy_reachable(const\
    \ Seq& p,const Seq& q,Eq eq={}) {\n    return left_neighbor_copy_detail::scan(p,q,eq,[](auto,auto){});\n\
    }\ntemplate<class Seq,class Eq=std::equal_to<>>\nstd::optional<std::uint64_t>\
    \ left_neighbor_copy_count(const Seq& p,const Seq& q,Eq eq={}) {\n    const auto\
    \ h=left_neighbor_copy_detail::solve<false>(p,q,eq);\n    if(!h)return std::nullopt;\n\
    \    return h->count;\n}\ntemplate<class Seq,class Eq=std::equal_to<>>\nstd::optional<LeftNeighborCopyPlan>\
    \ left_neighbor_copy_plan(const Seq& p,const Seq& q,Eq eq={}) {\n    return left_neighbor_copy_detail::solve<true>(p,q,eq);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftNeighborCopyPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftNeighborCopyPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// One operation writes a[i] =\
    \ a[i-1] for 1 <= i < N. A sweep copies\n// left-to-right to destinations source+1,...,last,\
    \ at unit cost per write.\nstruct LeftNeighborCopyPlan {\n    struct Sweep { std::size_t\
    \ source, last; };\n    std::uint64_t count=0;\n    std::vector<Sweep> sweeps;\
    \ // execution order, sources strictly decreasing\n    template<class Visit>\n\
    \    void for_each_copy(Visit visit) const {\n        for(auto [source,last]:sweeps)\n\
    \            for(auto i=source;i<last;) visit(++i);\n    }\n};\n\nnamespace left_neighbor_copy_detail\
    \ {\ntemplate<class Seq,class Eq,class Emit>\nbool scan(const Seq& p,const Seq&\
    \ q,Eq& eq,Emit emit) {\n    using S=std::size_t;\n    const S n=p.size();if(n!=q.size())return\
    \ false;\n    S upper=n,active=n,right=0; // upper is an exclusive bound on candidate\
    \ origins\n    for(S w=n;w;--w) {\n        upper=std::min(upper,w);\n        while(upper\
    \ && !eq(p[upper-1],q[w-1])) --upper;\n        if(!upper)return false;\n     \
    \   const S src=upper-1;\n        if(src!=active) {\n            if(active<right)emit(active,right);\n\
    \            active=src;right=w-1;\n        }\n    }\n    if(active<right)emit(active,right);\n\
    \    return true;\n}\ntemplate<bool Keep,class Seq,class Eq>\nstd::optional<LeftNeighborCopyPlan>\
    \ solve(const Seq& p,const Seq& q,Eq& eq) {\n    LeftNeighborCopyPlan plan;\n\
    \    bool overflow=false;\n    const bool feasible=scan(p,q,eq,[&](std::size_t\
    \ s,std::size_t r) {\n        const auto d=r-s;\n        if(d>std::numeric_limits<std::uint64_t>::max()-plan.count)\
    \ overflow=true;\n        else plan.count+=static_cast<std::uint64_t>(d);\n  \
    \      if constexpr(Keep) plan.sweeps.push_back({s,r});\n    });\n    if(!feasible)return\
    \ std::nullopt;\n    if(overflow)throw std::overflow_error(\"left-neighbor copy\
    \ count exceeds uint64\");\n    return plan;\n}\n} // namespace left_neighbor_copy_detail\n\
    \ntemplate<class Seq,class Eq=std::equal_to<>>\nbool left_neighbor_copy_reachable(const\
    \ Seq& p,const Seq& q,Eq eq={}) {\n    return left_neighbor_copy_detail::scan(p,q,eq,[](auto,auto){});\n\
    }\ntemplate<class Seq,class Eq=std::equal_to<>>\nstd::optional<std::uint64_t>\
    \ left_neighbor_copy_count(const Seq& p,const Seq& q,Eq eq={}) {\n    const auto\
    \ h=left_neighbor_copy_detail::solve<false>(p,q,eq);\n    if(!h)return std::nullopt;\n\
    \    return h->count;\n}\ntemplate<class Seq,class Eq=std::equal_to<>>\nstd::optional<LeftNeighborCopyPlan>\
    \ left_neighbor_copy_plan(const Seq& p,const Seq& q,Eq eq={}) {\n    return left_neighbor_copy_detail::solve<true>(p,q,eq);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeftNeighborCopyPlan.hpp
  requiredBy:
  - tests/daily_left_neighbor_copy_plan.cpp
  - benchmarks/left_neighbor_copy_plan.cpp
  timestamp: '2026-12-24 01:23:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeftNeighborCopyPlan.hpp
layout: document
title: "\u5DE6\u96A3\u306E\u5024\u3092\u30B3\u30D4\u30FC\u3057\u3066\u5217\u3092\u4E00\
  \u81F4\u3055\u305B\u308B\u6700\u5C0F\u56DE\u6570"
---

## 問題

列 $P,Q$ が与えられる。1 回で $1\le i<N$ を選び、**その時点での** $P_{i-1}$ を $P_i$ に代入できる。$P$ を $Q$ にできるか、可能なら最小代入回数と手順を求める。重複する値があってよい。左端は変えられず、値を左向きに運ぶこともできない。

例：$[0,1,0,0]\to[0,0,0,1]$。違う位置は 2 つだが、最短は **4 回**。まず位置 1 の値を右端まで運び、その後で位置 0 の値を位置 2 まで戻す。コピー先の順序は $2,3,1,2$（0 始まり）。当初から正しかった位置 2 も一時的に書き換える。

## 使用例

~~~cpp
#include "daily/algorithm/LeftNeighborCopyPlan.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,0,0}, q{0,0,0,1};
    assert(left_neighbor_copy_count(p,q) == 4);
    auto h = left_neighbor_copy_plan(p,q).value();
    h.for_each_copy([&](std::size_t i){ p[i]=p[i-1]; });
    assert(p==q);
}
~~~

## API

比較関数 `eq` を指定した場合の一致は、各位置の値が `eq` で同値であることを意味する。たとえば大文字・小文字を区別しなければ、変更できない先頭の `A` も目標の `a` と 0 回で一致する。

`eez::daily` 内。引数は同型の列で、要素の等値比較のみを用いる。最後に任意の同値関係 `eq` を渡せる。

| API | 結果 |
|---|---|
| `left_neighbor_copy_reachable(p,q)` | 到達できるか |
| `left_neighbor_copy_count(p,q)` | 最小回数。長さが違うか不可能なら `nullopt` |
| `left_neighbor_copy_plan(p,q)` | 最短の圧縮手順 `LeftNeighborCopyPlan`。不可能なら `nullopt` |
| `plan.count`, `plan.sweeps` | 最小回数 (`uint64_t`) と、実行順の `{source,last}` の列 |
| `plan.for_each_copy(visit)` | 各代入のコピー先 $i$ を 1 個ずつ `visit(i)` に渡す |

1 sweep は `source+1,...,last` を**左から右へ**順に書く。最小回数が `uint64_t` に収まらなければ回数・手順 API は `overflow_error`。空列同士や既に一致した列は 0 回。

3 つの問い合わせは、添字アクセスと比較を定数時間としていずれも **$O(N)$ 時間**。追加領域は判定・回数が $O(1)$、手順は $O(S)$（$S\le N$ は非空の sweep 数）。単位操作 $K$ 個をすべて列挙する場合だけ $O(K)$ 時間を要する。たとえば $N=200000$ で $K=9999999999$ の場合も、手順そのものを展開する必要はない。

## 手順の作り方

各セルに「その値は元の $P$ の何番目から来たか」という由来添字を付け、代入時に添字も一緒にコピーすると考える。添字列は最初から最後まで非減少で、セル $i$ の由来は $i$ 以下。従って最終的な由来列 $f$ には、$f_i\le i$、$P_{f_i}=Q_i$、$f_i\le f_{i+1}$ が必要である。

右から走査し、これらを満たす**最も右の由来** $g_i$ を選ぶ。候補位置は左にしか動かない。任意の可能な $f$ に対して $g_i\ge f_i$ が右からの帰納法で従うので、候補がなくなれば不可能である。

逆に $g$ が最後まで取れたら、同じ由来 $s$ が続く最後の目標位置を $r$ とし、$s+1$ から $r$ までコピーする。由来の大きい順なら、次に必要な由来の元セルを壊さない。後続の sweep は自分より右の目標区間に届かず、最終列は $Q$ になる。

## なぜ最短か

1 つの由来 $s$ が最終的に位置 $t$ に残るなら、元の $s$ から $t$ までの各辺でその由来を少なくとも 1 回運ぶ必要がある。別の由来を運んだ手は重ならない。

$Q$ の値が一定の極大区間 $[l,r]$ を一つ取る。任意の解でこの区間に使った由来を順に $s_0<s_1<\dots<s_h$、$s_j$ が最初に担当する目標位置を $u_j$ とする（$u_0=l$）。各由来の最終到達点までの距離を足した下界は

$$
(r-s_0)+\sum_{j=1}^h(u_j-1-s_j).
$$

$u_j\ge s_j$ なので、和の項が負になるのは $u_j=s_j$ のときの $-1$ だけ。つまり 1 手を節約できるのは、$l$ より後の**元から同じ値のセルで、そのセルの位置から再開**した場合だけである。$s_0\le g_l$ で、使える全由来は $g_r$ 以下だから、この区間の手数は少なくとも「$r-g_l$ から、$l<j\le g_r$ で $P_j=Q_l$ となる個数を引いた数」。

貪欲法では $s_0=g_l$。区間内では $g_i$ は $\min(i,g_r)$ 以下の最も右の同値セルなので、まさに上の全てのセルで再開し、それ以外では再開しない。この下界に等しい回数で運べる。異なる極大区間が同じ由来を使うことはないため、全区間で足しても最短である。

## 検証

短い二値・三値列では、実際の代入でできる全状態を有向 BFS し、全列対について可否・最短距離・単位手順の再生を照合する。より長い小入力では、各位置の全ての由来を候補にする別の二次 DP とも照合する。20 万要素の二次長の手順は展開せず、最後に書いた値を別の区間塗りで復元して確認する。
