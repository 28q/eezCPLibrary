---
title: 同じ終点への短い歩道を順に列挙 (KShortestWalk)
documentation_of: ../../daily/graph/KShortestWalk.hpp
---

重みが非負の有向グラフと固定した終点に対し、指定した始点から終点への歩道を、短いものから必要な件数だけ求める。
頂点や辺を繰り返す歩道を許し、辺 ID の列が違えば別々に数えます。
平行辺、自己ループ、重み 0 も使えます。

```cpp
#include "daily/graph/KShortestWalk.hpp"

int main() {
    using eez::daily::KShortestWalk;
    std::vector<KShortestWalk::Edge> edges;
    edges.push_back({0, 2, 3});
    edges.push_back({1, 2, 1});
    edges.push_back({0, 1, 1});
    KShortestWalk index(3, std::move(edges), 2);
    auto from0 = index.enumerate(0);
    auto from1 = index.enumerate(1);
    auto a = from0.next(), b = from1.next();
    if (!a || !b || a->cost != 2 || b->cost != 1) return 1;
    return from0.edge_ids(a->handle) != std::vector<int>{2, 1};
}
```

## API

型名は `eez::daily::KShortestWalk` です。頂点番号・辺 ID は 0 始まりです。
`Edge` は `from, to, weight` を持ち、重みは符号なし 64 bit 整数です。

- `KShortestWalk(n, edges, t)`: 静的な有向グラフと終点 t を渡す。終点が範囲外なら `std::invalid_argument`、辺端点が範囲外なら `std::out_of_range`。辺数は `INT_MAX` 未満。
- `enumerate(s) const`: 始点 s 用の独立した列挙器を返します。
  始点が範囲外なら `std::out_of_range`。元のインデックスに参照を保持するため、一時オブジェクトからは呼べない。列挙器を使い終わるまで元のインデックスを移動・破棄・置換しない。
- 列挙器の `next()`: 次の歩道の `cost` と `handle` を返します。
  列挙できる範囲の歩道が残っていなければ `std::nullopt`。同じコストの順番は未規定。
  到達可能な重み 0 の閉路により、同じコストの歩道が無限にある場合もある。その同値クラスより重い歩道まで順位が進むとは限らない。
- 列挙器の `edge_ids(handle) const`: 取り出した歩道を辺 ID の列として復元します。
  ハンドルは取得した列挙器に属し、その後に `next()` を呼んでも使える。未取得の数値や他の列挙器のハンドルは使わない。
  現在の取得件数以上のハンドルは `std::out_of_range`。別列挙器から渡した同じ数値を検出する仕組みはない。

始点と終点が同じなら空の歩道も数えます。一度終点を通ったあと、別の辺を経由して
再び終点に戻る歩道も対象です。コストが `UINT64_MAX` を超える歩道だけは列挙せず、
ちょうど `UINT64_MAX` のコストは有効。グラフ上で終点に到達できても、最短歩道のコストがその上限を超える場合、最初から `next()` は `nullopt`。

[Eppstein の方法](https://www.ics.uci.edu/~eppstein/pubs/Epp-SJC-98.pdf)に従い、
最短路木の辺と、それ以外の辺への寄り道に分けます。
寄り道の候補を永続左偏木で共有し、列挙器ではコストの優先度付きキューで扱います。
頂点数を $N$、辺数を $M$、その和を $X$ とする。
前処理は $$O(X\log X)$$（$X=1$ は定数時間）、領域は $$O(X+N\log M)$$（$M\le1$ は $$O(X)$$）。
1 列挙器で先頭 $K$ 件を取り出す時間は $O(K\log K)$、追加領域は $O(K)$。
辺数 $L$ の歩道を復元する時間と一時領域は $O(L)$。復元を呼ぶまで辺列自体は保存しない。先頭 $1$ 件までの列挙と辺を含まない歩道の復元は時間・追加領域とも定数。
