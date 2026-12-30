---
title: 二つの点の同時直進移動による指定点のみの吸収到達
documentation_of: ../../daily/algorithm/TwoMarbleTilt.hpp
---

壁、穴、赤玉、青玉の盤を一方向に傾けると両方の玉が止まるまで転がる。指定した手数以内で、青玉を落とさず赤玉を落とす最短列を求める。

## API

`two_marble_tilt(board,red,blue,hole,limit=10,states=2000000)`（名前空間 `eez::daily::board`）

`.` は床、`#` は壁。三つの初期位置は互いに異なる床。`solved` は最短列、`impossible` は指定手数以内に解なし、`state_limit` は記憶上限で未確定。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoMarbleTilt.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=two_marble_tilt({"...","..."},{0,0},{1,0},{0,2}); assert(r.verdict==MazeVerdict::solved && r.commands=="R");
}
~~~
{% endraw %}

## 判定の根拠

玉の位置対を幅優先探索する。一旦互いを無視して転がす。同じ床で止まったら、より長く進んだ後方の玉だけ一マス戻す。穴を通る場合は消えるので衝突しない。

## 計算量と契約

保存した状態数を $S$、長辺を $L$ とすると時間 $O(HW+S(L+\log(S+1)))$、領域 $O(HW+S)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
