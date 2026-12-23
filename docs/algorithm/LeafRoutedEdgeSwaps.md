---
title: 辺交換による列の並べ替え（出力回数の上限を保証）
documentation_of: ../../daily/algorithm/LeafRoutedEdgeSwaps.hpp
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
