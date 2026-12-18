---
title: 指定辺を通る最短歩道 (RequiredEdgeWalk)
documentation_of: ../../daily/graph/RequiredEdgeWalk.hpp
---

非負重み付きグラフ、始点と終点、通過が必須の辺が与えられる。全ての指定辺を通る始点から終点への歩道の最小費用を求める。

## 問題例

複数の橋をすべて渡る移動について、順序と各橋を渡る向きを自由にして最小費用を求める。[ABC369 E](https://atcoder.jp/contests/abc369/tasks/abc369_e) のように指定辺だけがクエリごとに変わる場合、通常の最短距離を使い回せる。

## API

- `minimum_required_edge_walk(s, t, required, distance)`: 各 `RequiredWalkEdge{from,to,cost,reversible}` を通る。`reversible` が真なら同じ費用で逆向きも許す。
- `distance(u,v)` は非負の通常の最短距離を返し、到達不能なら `nullopt`。指定辺も通常の移動に使ってよい。
- 到達不能なら `nullopt`、可能なら `cost` と指定辺を通る順序 `service`。各要素は入力順の `index` と逆向きかどうかを表す `reversed`。同じ辺の複数指定は別々の通過を要求する。
- `service` は全歩道ではない。必要なら隣接する指定辺の間を元の最短経路で補う。指定が 17 件以上なら `std::length_error`。指定辺や照会した距離が負なら `std::invalid_argument`。歩道が存在しても最小費用が `long long` に収まらない場合は `std::overflow_error`。

## 計算量

時間 $O(2^K K^2)$、領域 $O(2^K K)$。
$K$ は指定辺数。距離計算を別として、距離関数の呼び出しは $O(K^2)$。指定辺がない場合は始点・終点間の距離だけを問い合わせます。 C++20、AVX2 不要です。

指定辺を通過する順序と向きを部分集合 DP で求める。連続する指定辺の間は、通常の最短歩道で結ぶ。

```cpp
#include "daily/graph/RequiredEdgeWalk.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<RequiredWalkEdge> edges{ {3,1,2,true} };
        const auto a = minimum_required_edge_walk(0,3,edges,[](int u,int v) {
            return std::optional<long long>{u < v ? v-u : u-v};
        });
        assert(a && a->cost == 3 && a->service[0].reversed);
}
```
