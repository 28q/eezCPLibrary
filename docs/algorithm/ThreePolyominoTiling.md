---
title: 三枚のポリオミノを回して 4×4 の目標に敷く
documentation_of: ../../daily/algorithm/ThreePolyominoTiling.hpp
---

$4\times4$ で表した三枚のポリオミノに対し、個別の九十度回転と平行移動だけで、指定したセル群をちょうど一度ずつ埋める配置を求める。反転不可。

## API

`three_polyomino_tiling(pieces,target)`（名前空間 `eez::daily::board`）

`array<Bits,3>` と目標の `Bits`。`optional<array<PolyominoPlacement,3>>` の `{quarter_turns,dr,dc}` は元の 4×4 座標で時計回りに回した後に加えるずれ。空ピースも可。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreePolyominoTiling.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    eez::daily::board::Bits unit={"1000","0000","0000","0000"};
    auto p=three_polyomino_tiling({unit,unit,unit},{"1110","0000","0000","0000"});
    assert(p.has_value());
}
~~~
{% endraw %}

## 判定の根拠

各向きの塗りセルがすべて盤内かつ目標内に収まる平行移動を列挙する。一枚目と二枚目の配置が交差しなければ、三枚目が埋めるべき残りの 16 bit マスクは一意。三枚目の配置辞書を引いて完全被覆を確かめる。

## 計算量と契約

固定 4×4。異なる合法配置数を $A,B,C$ とすると、候補列挙後は $C\ge2$ で時間 $O((AB+C)\log C)$、空間 $O(A+B+C)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
