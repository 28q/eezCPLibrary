---
title: 時間区間付き二部グラフ判定
documentation_of: ../../daily/graph/OfflineDynamicBipartite.hpp
---

各無向辺が有効な時間区間と照会時刻の列に対し、各時刻の二部性、非二部連結成分数、指定頂点対の色の関係を求める。

辺の有効区間は $[begin,end)$。時刻は `int64_t` で、負の時刻も使えます。空区間は辺が有効になりません。自己ループは非二部成分を作る。並行辺・同時刻照会を許す。連結な頂点対でも、属する成分に奇閉路があると色の関係は矛盾とする。

## 問題例

道路が開通・閉鎖する。各時刻に全都市を二色に分けられるか、四角形や三角形を含む成分で指定二都市の色が同じか調べる。

## API

`offline_dynamic_bipartite(n, edges, queries)`。辺型は `ActiveBipartiteEdge{begin,end,u,v}`、質問型は `TemporalParityQuery{time,u,v}`。頂点番号は $0$ 始まり。両端を $-1$ にしたときだけ全体の照会になり、一方だけの省略はできません。
- `components, non_bipartite, bipartite()`: 連結成分数、非二部成分数、全体の二部性。
- `relation`：順に `ParityStatus::not_queried`、`disconnected`、`inconsistent`、`same`、`opposite` のいずれか。別成分の矛盾は、指定対が属する二部成分内での色の関係には影響しません。

結果の並びは時刻順ではなく、照会を渡した順です。

## 計算量

頂点数 $N$、辺数 $M$、照会数 $Q>0$ に対して時間 $O(N+(M+Q)\log(Q+2)\log(N+2))$、領域 $O(N+Q+M\log(Q+2))$。照会を時刻順に並べ、有効区間をセグメント木に載せ、パリティ付き Union–Find を巻き戻す。$Q=0$ では辺入力の検査だけを行います。

```cpp
#include "daily/graph/OfflineDynamicBipartite.hpp"
int main() {
    std::vector<eez::daily::ActiveBipartiteEdge> e={ {0,5,0,1},{1,3,1,1} };
    std::vector<eez::daily::TemporalParityQuery> q={ {1},{3,0,1} };
    auto a=eez::daily::offline_dynamic_bipartite(2,e,q);
    return !(!a[0].bipartite() && a[1].relation==eez::daily::ParityStatus::opposite);
}
```
