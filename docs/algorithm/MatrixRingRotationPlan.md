---
title: 同心長方形外周の独立循環移動による行列一致の最少総手数
documentation_of: ../../daily/algorithm/MatrixRingRotationPlan.hpp
---

二つの整数盤面に対し、同心長方形の各外周を独立に一セルずつ両方向へ循環移動して一致させる最小総手数を求める。中央に残る一直線のセルは動かない。

## API

`matrix_ring_rotation_plan(p,q)`（名前空間 `eez::daily::board`）

`optional<RingRotationPlan>` の `moves` と外側からの `offsets`。時計回り列挙を基準に、正のずれ $s$ は目標の位置 $i$ が元の位置 $(i+s)\bmod L$ を読む意味。周期的な値の重複もよい。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MatrixRingRotationPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=matrix_ring_rotation_plan({{1,2},{4,3}},{{2,3},{1,4}});
    assert(v && v->moves==1 && v->offsets[0]==1);
}
~~~
{% endraw %}

## 判定の根拠

各外周は互いに素なので独立。目標値の列をパターンにし、元の外周の二重列に対して KMP を走らせると全回転量が得られる。それぞれ時計回りと反時計回りの短い方を比較し、外周ごとの最小手数を加える。中央の非外周領域はそのまま照合する。

## 計算量と契約

時間 $O(HW)$、出力を除く追加空間 $O(H+W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
