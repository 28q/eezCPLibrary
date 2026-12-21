---
title: 有向グラフの強橋 (DirectedStrongBridges)
documentation_of: ../../daily/graph/DirectedStrongBridges.hpp
---

有向多重グラフが与えられる。1 本削除すると強連結成分の個数が増える辺をすべて求める。

## 問題例

一方向の通信回線を一つの故障で取り除いたとき、相互通信できていた端末が分断される回線を列挙する。

## API

- `directed_strong_bridges(n,edges)`: 頂点数と有向辺の端点列を渡す。平行辺は入力 ID で区別し、自己ループは強橋にならない。
- 各 `DirectedStrongBridge` の `edge` は入力辺 ID。`root` は元の強連結成分内で頂点 ID が最小の頂点。
- `disconnects_from_root`: 辺を消すと根からその辺の終点へ到達できない。
- `disconnects_to_root`: 辺を消すとその辺の始点から根へ到達できない。少なくとも一方が真。
- 入力辺 ID 昇順で返す。各フラグは指定辺だけを取り除いた場合の到達を表す。異なる元成分を結ぶ辺は強橋にならない。
- 空グラフでは空列。負の頂点数は `std::invalid_argument`、頂点数が `INT_MAX` なら `std::length_error`、範囲外の端点は `std::out_of_range`。

## 計算量

頂点数 $N$、辺数 $M$。強連結成分 $C$ の頂点数を $N_C$、自己ループ以外の内部辺数を $M_C$ とすると、時間 $O(N+M+\sum_C M_C\log N_C)$、領域 $O(N+M)$。

自己ループ以外の内部辺がない成分では和の項を数えない。
成分をまたぐ辺や自己ループは支配木に渡さない。サイクルのないグラフでは強連結成分分解と入力辺の走査だけで済む。終点の支配部分木の外にある入辺の始点には、終点を避けて到達できます。そのため入辺候補が一つだけなら必須です。参考：[Italiano・Laura・Santaroni](https://doi.org/10.1016/j.tcs.2011.11.011)。本実装の時間は利用する支配木アルゴリズムの上界です。 C++20、AVX2 不要です。

元の各強連結成分で正向き・逆向きの支配木を求め、ある頂点の支配部分木の外からその頂点に直接入る辺が一つだけのとき、その辺を記録する。

```cpp
#include "daily/graph/DirectedStrongBridges.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {0, 1}, {1, 0} };
    const auto bridges = directed_strong_bridges(2, edges);
    assert(bridges.size() == 1 && bridges[0].edge == 2 && bridges[0].disconnects_to_root);
}
```
