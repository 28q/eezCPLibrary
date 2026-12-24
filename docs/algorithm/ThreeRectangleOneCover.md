---
title: 黒マスを非交差の三長方形で覆う最小面積
documentation_of: ../../daily/algorithm/ThreeRectangleOneCover.hpp
---

二値盤で全黒マスを覆い、各一個以上の黒マスを含む互いに重ならない軸平行長方形をちょうど三つ選び、面積和を最小化する。

## API

`three_rectangle_one_cover(P)`（名前空間 `eez::daily::board`）

`nullopt` は黒が3個未満。`area` と `boxes` を返す。各箱の行区間 `[t,b)`、列区間 `[l,r)` は半開で、辺や角での接触は可。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeRectangleOneCover.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=three_rectangle_one_cover({"10101"}); assert(r && r->area==3);
}
~~~
{% endraw %}

## 判定の根拠

各箱対は水平か垂直に分離できる。三対のうち同軸の二対に共通する箱は、片側に偏っていればその箱を、両側に分かれていれば端の箱を一本の直線で切り離せる。二段の切断六配置を列挙し各領域を黒マスの外接矩形へ縮める。

## 計算量と契約

時間 $O(HW+(H^2+W^2+HW)(\log(H+1)+\log(W+1)))$、領域 $O(HW)$。外接矩形の四境界は二次元累積和と二分探索で求める。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
