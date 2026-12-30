---
title: 一行と一列を1にして最大四連結成分サイズを最大化
documentation_of: ../../daily/algorithm/LargestIslandPaintCross.hpp
---

二値盤面に対し、一行と一列を選び、その全セルを陸にする。四近傍で連結な最大の島の面積と選択する行列を求める。

## API

`largest_island_paint_cross(p)`（名前空間 `eez::daily::board`）

`IslandPaintCross{area,center}`。`center` の行・列を両方塗る。空盤面なら面積零・中心 `{-1,-1}`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LargestIslandPaintCross.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=largest_island_paint_cross({"000","000","000"});
    assert(p.area==5);
}
~~~
{% endraw %}

## 判定の根拠

各島の占める行番号・列番号は連続区間。塗る線が対応区間またはその隣にあれば島が十字と連結する。島面積をこの行範囲・列範囲へ加算し、両方が当たる交差長方形で一度引く。元の海で新たに塗ったセル数も加える。元の最大島を通す十字を選べるため、十字に接しない島を個別に比較しなくても全体最適を失わない。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
