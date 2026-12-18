---
title: 有向グラフのオイラー閉路数 (DirectedEulerCircuitCount)
documentation_of: ../../daily/graph/DirectedEulerCircuitCount.hpp
---

各辺を入力 ID で区別する有向グラフが与えられる。すべての辺を一度ずつ使う閉路を、巡回シフトを同一視して数える。

## 問題例

平行辺や自己ループを持つ有向多重グラフで、出発辺を固定したオイラー閉路の通り数を素数で割った余りを求める。

## API

- `count_directed_euler_circuits<F>(n,edges)`: 辺は端点 `pair<int,int>` の列。平行辺・自己ループは入力 ID ごとに区別する。
- `cyclic` は巡回シフトを同一視した個数。辺があるとき、任意の一つの辺 ID を先頭に固定した個数と一致。
- `by_start[v]` は先頭頂点を $v$ に固定し、辺 ID 列を区別した個数。辺があるグラフの孤立頂点では $0$。辺がある場合、各始点の個数は cyclic とその始点の出次数の積。
- `exists` は閉路が存在するか。体の標数によって個数が $0$ になっても、存在すれば `true`。
- 空辺集合では exists=true、cyclic=1、各 by_start[v]=1 とする。頂点もなければ by_start は空。
  辺があり、次数不均衡または辺に接する頂点が強連結でなければ exists=false で、個数は全て0。`F` は厳密な体。例えば素数法の `ModInt<P>`。出次数以上の標数は不要で、個数の剰余が 0 でも `exists` とは独立。

逆向きの辺列と同一視する規約ではなく、同一視するのは巡回シフトだけ。負の頂点数は `std::invalid_argument`、範囲外端点は `std::out_of_range`。入力辺数が `INT_MAX` を超える場合は `std::length_error`。

## 計算量

時間 $O(N+M+K^3)$、領域 $O(N+M+K^2)$。
$N$ は頂点数、$M$ は辺数、$K$ は辺に接する頂点数。体の演算を定数時間とする。辺なし・存在条件不成立では行列を作らず時間・領域 $O(1+N+M)$。 C++20、AVX2 不要です。

オイラー閉路の存在を検査して、BEST 定理で最後に使う出辺の木と、それ以外の出辺の順序を数える。

```cpp
#include "daily/graph/DirectedEulerCircuitCount.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using F = ModInt<998244353>;
    const std::vector<std::pair<int,int>> e{ {0, 0}, {0, 0}, {0, 0} };
    const auto x = count_directed_euler_circuits<F>(1, e);
    assert(x.exists && x.cyclic == F(2) && x.by_start[0] == F(6));
}
```
