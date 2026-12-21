---
title: ちょうど指定本数の辺を通る最小費用の歩道 (ExactLengthWalk)
documentation_of: ../../daily/graph/ExactLengthWalk.hpp
---

重み付き有向多重グラフが与えられる。指定した始点・終点に対し、ちょうど $K$ 本の辺を通る歩道の最小費用を求める。

## 問題例

道路の通過回数が指定されたとき、同じ道路を繰り返し通ることも許して、最安の移動列を求める。

## API

- `ExactLengthWalkIndex(n,arcs,max_length,max_cells=2000000)`: `ExactWalkArc{from,to,cost}` の列を前処理する。
- `cost(s,t,k)`: ちょうど $k$ 本の辺を通る最小費用。存在しなければ `nullopt`。
- `walk(s,t,k,output_limit=1000000)`: 同じ最小費用と、元の頂点 ID・辺 ID の列を返す。有限な結果なら頂点列は $k+1$ 要素、入力辺 ID 列は $k$ 要素で、いずれも通過順。解なしは `nullopt`。`output_limit` は辺数の上限で、解がある場合だけ適用する。$k=0$ は出力上限が $0$ でも始点一つを返せる。上限超過は `std::length_error`。
- 閉路・自己ループ・平行辺・負重みを許す。長さは辺数であり、同じ頂点や辺を繰り返してよい。長さ $0$ では始点と終点が同じ場合のみ費用 0。
- 問い合わせ長が max_length を超える場合や頂点 ID が範囲外の場合は std::out_of_range。
前処理では長さ予算 $L$ のビット長を $b$（$L=0$ なら $b=0$）として、$N^2b$ セルが max_cells 以下でなければならない。
$L>0$ では $L$ と全辺の費用絶対値の最大の積が INT64_MAX 以下であること。超過は std::overflow_error。$L=0$ では辺の端点は検査するが、費用表は作らない。

## 計算量

頂点数 $N\ge1$、辺数 $M$、前処理する最大辺数のビット長 $b$ とする。$b\ge2$ の構築は時間 $O(M+bN^3)$、領域 $O(bN^2)$。$b=1$ の構築は時間 $O(M+N^2)$・領域 $O(N^2)$。$b=0$ では辺の検査だけを $O(M)$ 時間・定数領域で行う（辺がなければ定数時間）。
照会の辺数を $K$、$K$ の立っているビット数を $p$ とすると、費用照会は $O(N+N^2p+\log(K+1))$、一時領域 $O(N)$。復元の追加時間は出力 $O(K+1)$、復元付き照会の一時領域は出力込みで $O(N+Np+K)$。解なしや出力上限超過でも、費用と復元用中継情報は先に求める。[CSES: Graph Paths II](https://cses.fi/problemset/task/1724) の最小費用問い合わせに対応します。 C++20、AVX2 不要です。

2 の冪本の辺を使う最小費用の表を min-plus 積で倍化し、問い合わせ本数の 2 進展開に従って連結する。復元では、各表の中継頂点をたどって入力辺 ID を得る。

```cpp
#include "daily/graph/ExactLengthWalk.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<ExactWalkArc> arcs{ {0, 1, 4}, {1, 1, -2} };
    const ExactLengthWalkIndex index(2, arcs, 4);
    const auto route = index.walk(0, 1, 3);
    assert(route && route->cost == 0 && route->edges.size() == 3);
}
```
