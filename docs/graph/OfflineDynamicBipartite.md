---
title: 辺の追加・削除付き二部グラフ判定（オフライン）
documentation_of: ../../daily/graph/OfflineDynamicBipartite.hpp
---

各無向辺が有効な時間区間と照会時刻の列に対し、各時刻の二部性、非二部連結成分数、指定頂点対の色の関係を求める。

辺の有効区間は $[begin,end)$。時刻は `int64_t` で、負の時刻も使えます。空区間は辺が有効になりません。自己ループは非二部成分を作る。並行辺・同時刻照会を許す。連結な頂点対でも、属する成分に奇閉路があると色の関係は矛盾とする。

## 問題例

有効期間付き無向辺に対し、各時刻の二部グラフ判定、指定二頂点の連結性・二部彩色での色の関係を求める。

## API

`offline_dynamic_bipartite(n, edges, queries)`。辺型は `ActiveBipartiteEdge{begin,end,u,v}`、質問型は `TemporalParityQuery{time,u,v}`。頂点番号は $0$ 始まり。両端を $-1$ にしたときだけ全体の照会になり、一方だけの省略はできません。
- `components, non_bipartite, bipartite()`: 連結成分数、非二部成分数、全体の二部性。
- `relation`：順に `ParityStatus::not_queried`、`disconnected`、`inconsistent`、`same`、`opposite` のいずれか。別成分の矛盾は、指定対が属する二部成分内での色の関係には影響しません。

結果は照会の入力順。負の頂点数・逆転した有効区間は `std::invalid_argument`。範囲外の頂点は `std::out_of_range`（空区間の辺も端点を検査する）。

## 計算量

頂点数を $N$、辺数を $M$、照会数を $Q$、うち頂点対を指定した数を $B$ とする。
照会を同時刻のものも含めて時刻順に並べ、辺の有効区間をセグメント木の基本区間に分解した登録件数を $A$ とする。どの照会時刻にも有効でない辺は登録されない。

- $Q>0$：時間 $O(N+(M+Q)\log(Q+1)+(A+B)\log(N+2))$、領域 $O(N+Q+A)$。$A=O(M\log(Q+1))$。
- $Q=0$：頂点数と辺の検査のみ。時間 $O(M)$、追加領域 $O(1)$。この検査は辺がなければ定数時間。

時刻のセグメント木をたどりながら、パリティ付き Union–Find を巻き戻す。

```cpp
#include "daily/graph/OfflineDynamicBipartite.hpp"
int main() {
    std::vector<eez::daily::ActiveBipartiteEdge> e={ {0,5,0,1},{1,3,1,1} };
    std::vector<eez::daily::TemporalParityQuery> q={ {1},{3,0,1} };
    auto a=eez::daily::offline_dynamic_bipartite(2,e,q);
    return !(!a[0].bipartite() && a[1].relation==eez::daily::ParityStatus::opposite);
}
```
