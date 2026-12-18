---
title: 双方向ダイクストラ法 (BidirectionalDijkstra)
documentation_of: ../../daily/graph/BidirectionalDijkstra.hpp
---

非負辺長の固定有向グラフと始点・終点の組が与えられる。各組について最短距離と、入力の辺 ID からなる経路を求める。

## 問題例

固定の道路網で、毎回異なる出発地と目的地の最短距離を一組ずつ求める。

## API
- `BidirectionalDijkstra(n, arcs)`: 辺 `Arc{from, to, length}` を登録する。辺 ID は入力順。自己ループ、多重辺、長さ 0 を許す。
- `shortest(s, t)`: 最短距離と辺 ID 列を返す。到達不能なら外側が `nullopt`。到達可能だが最短距離が `uint64_t` を超える場合、距離だけが `nullopt`、辺列は到達を示す歩道（最短とは限らない）。
- `s == t` は長さ 0 の空経路。範囲外頂点は例外。作業領域を再利用するため同じインスタンスへの同時呼び出しは不可。
## 計算量

構築$O(N+M)$、1 クエリ（走査した辺数を $A$、返す辺数を $P$ とする）$O((A+1)\log(A+2)+P)$、領域$O(N+M)$。
最悪時には全辺を両方向から走査する。クエリごとに全頂点の作業変数を初期化せず、世代番号を使う（世代が一周したときのみ $O(N)$ で消去）。 C++20、AVX2 不要です。

始点側は元の向き、終点側は逆向きの辺で探索する。両方向の未確定最小距離の和が暫定解以上なら探索を打ち切る。

```cpp
#include "daily/graph/BidirectionalDijkstra.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using R = BidirectionalDijkstra;
    const std::vector<R::Arc> arcs{ {0,1,5}, {0,2,1}, {2,1,2} };
    R index(3,arcs);
    const auto route = index.shortest(0,1);
    assert(route && route->length == 3);
    assert((route->edges == std::vector<std::size_t>{1,2}));
}
```
