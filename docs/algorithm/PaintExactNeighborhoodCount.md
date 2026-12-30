---
title: 既知の色を保つ極大同値区間数指定の最小彩色費用
documentation_of: ../../daily/algorithm/PaintExactNeighborhoodCount.hpp
---

固定された色と未着色点をもつ列で、未着色点の各色の価格が与えられる。着色後の極大単色区間数をちょうど G にする。 最小費用と全ての最終色。

## API

`eez::daily::paint_exact_neighborhood_count(p,colors,groups,price,cells)`

未着色は −1、色は 0,…,C−1。価格は N×C の行優先配列で非負。既着色点は無料で固定。不正・不能は std::nullopt、既定 800 万セル超過は std::length_error。

**計算量：** $O(NGC)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PaintExactNeighborhoodCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,1,-1},c{1,9,0,0,1,9};
    auto a=paint_exact_neighborhood_count(p,2,3,c);
    assert(a && a->cost==2 && (a->colors==std::vector<int>{0,1,0}));
}
~~~

## 成立する理由

左から色を決め、最後の色と区間数を状態にする。同色を続ければ区間数は変わらず、異なる色なら一つ増える。ある色以外で最も安い前駆は、区間数ごとに最安色と次点色を一つずつ持つだけで定数時間に得られる。
