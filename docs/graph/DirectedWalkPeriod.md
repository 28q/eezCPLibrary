---
title: 有向グラフの閉歩道長の周期と剰余 (DirectedWalkPeriod)
documentation_of: ../../daily/graph/DirectedWalkPeriod.hpp
---

非負整数の辺長を持つ有向グラフが与えられる。各強連結成分で閉歩道の長さの最大公約数を求め、同じ成分の二頂点間で歩道長が持ちうる剰余を求める。

## 問題例

有向グラフの中で、頂点間の移動にちょうど $K$ ステップ使えるかを大きな $K$ について調べる。成分の周期と移動先までの剰余が合わなければ、その長さの歩道はない。

## API

- `DirectedWalkPeriod(n,arcs)`: `WalkPeriodArc{from,to,length=1}` から構築する。辺長は非負の `uint64_t`。成分内の全辺長合計は同型に収まること。
- `component(v)` は強連結成分番号、`period(v)` は閉歩道長の最大公約数。正の長さの閉歩道がなければ周期は 0。
- `congruence(u,v)` は同じ成分なら `period,residue`、異なる成分なら `nullopt`。`allows(length)` は可能な長さの必要条件で、正の周期では十分大きい長さについて十分条件にもなる。小さい長さの到達可能性までは判定しない。
- 周期 0 の場合は長さ 0 のみ可能。空歩道を含む。

## 計算量

時間 $O(N+M\log(W+2))$、取得 $O(1)$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は辺数、$W$ は一つの成分内の辺長合計の最大値。 C++20、AVX2 不要です。

成分内の根から任意の経路で到達した長さを各頂点に持たせる。各辺を使った場合の到達長の差を集め、その絶対値の最大公約数を取る。

```cpp
#include "daily/graph/DirectedWalkPeriod.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<WalkPeriodArc> arcs{ {0,1,2}, {1,0,4}, {0,0,10} };
        const DirectedWalkPeriod p(2,arcs);
        const auto a=p.congruence(0,1);
        assert(a && a->period==2 && a->residue==0 && !a->allows(5));
}
```
