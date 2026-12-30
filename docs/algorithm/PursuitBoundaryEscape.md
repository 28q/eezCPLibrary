---
title: 複数始点の最早到達時刻を厳密に下回る境界への最短路
documentation_of: ../../daily/algorithm/PursuitBoundaryEscape.hpp
---

壁付きの盤で主人公と複数の追手が同時に毎手一歩ずつ動く。追手が待つ場合も含め、同じ時刻に同じマスを使わずに境界に達する最短経路を求める。

## API

`pursuit_boundary_escape(terrain,runner,pursuers)`（名前空間 `eez::daily::board`）

`#` は壁、`.` は床。全初期位置は床。境界到着で終了し外へ出る一手は数えない。開始時の重なりも不可能。返値は `URDL` の移動列または `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PursuitBoundaryEscape.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=pursuit_boundary_escape({"...","...","..."},{1,1},{{0,0}}); assert(p && p->size()==1);
}
~~~
{% endraw %}

## 判定の根拠

追手の多点BFSで各マスを使用できなくなる最初の時刻を得る。主人公の到着時刻がそれより厳密に早い遷移だけを探索する。到着が早いほど将来使える辺は減らない。

## 計算量と契約

追手の数を $M$ として時間 $O(HW+M)$、追加領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
