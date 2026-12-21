---
title: 周期的な時刻表の最早到着・最遅出発 (PeriodicTimetableRoutes)
documentation_of: ../../daily/graph/PeriodicTimetableRoutes.hpp
---

辺ごとの始発時刻、運行間隔、所要時間、任意の終発上限が与えられる。待ち時間を許して、指定時刻以降に出発する最早到着経路、または指定時刻までに到着する最遅出発経路を求める。

## 問題例

同じ間隔で発車する電車を乗り継ぐ。今から最も早く到着する時刻と、到着期限に間に合う最も遅い出発時刻の両方を求める。[ABC192 E](https://atcoder.jp/contests/abc192/tasks/abc192_e) は最早到着のみの例。

## API

- `PeriodicTimetableRoutes(n,arcs)`: 有向辺 `PeriodicTripArc{from,to,first,period,duration,last}` を構築する。`last` は発車時刻の上限（含む）で省略可能。`period==0` は一便のみ。
- `earliest(u,v,ready)`: `ready` 以降に乗車する最早到着。`latest(u,v,deadline)`: `deadline` までに到着する最遅出発。
- 可能なら実際の出発・到着時刻と、元の辺 ID・乗車時刻・降車時刻を順に返す。乗換時間は 0。該当経路がなければ `nullopt`。始点と終点が同じなら指定時刻の空経路。
- 時刻と所要時間は `uint64_t`。計算範囲外に到着する便は利用できない。

## 計算量

構築 $O(N+M)$、一回の経路計算 $O((N+M)\log M)$、領域 $O(N+M)$。辺数が $1$ 以下なら一回の経路計算は $O(N)$。
$N$ は頂点数、$M$ は運行パターン数。周期ごとの便を展開しません。 C++20、AVX2 不要です。

辺ごとに次の発車時刻を定数時間で求めて前向きに Dijkstra 法を適用する。最遅出発では辺を逆に見て、到着期限を満たす最後の発車時刻を使う。

```cpp
#include "daily/graph/PeriodicTimetableRoutes.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<PeriodicTripArc> trains{ {0,1,0,3,2}, {1,2,0,4,3} };
        const PeriodicTimetableRoutes t(3,trains);
        assert(t.earliest(0,2,0)->arrival==7);
        assert(t.latest(0,2,11)->departure==6);
}
```
