---
title: 二値ごとの四連結成分数を指定した格子構成
documentation_of: ../../daily/algorithm/TwoColorIslandCountCanvas.hpp
---

正整数 $A,B$ と幅 $W$ に対し、白の四近傍連結成分がちょうど $A$ 個、黒がちょうど $B$ 個の盤を構成する。

## API

`two_color_island_count_canvas(zeros,ones,width=100)`（名前空間 `eez::daily::board`）

`'0'` は白、`'1'` は黒。幅 3 以上、高さは必要分を自動選択。面積上限超過は `length_error`。高さの最小化は行わない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoColorIslandCountCanvas.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto g=two_color_island_count_canvas(2,3,5); assert(g.size()==6 && g[0].size()==5);
}
~~~
{% endraw %}

## 判定の根拠

白地・黒地の二帯を用意し、各帯に逆色の独立した一点島を一個おきに置く。帯の間は単色のままなので一点島同士は接触せず、各背景は縦横につながったまま。

## 計算量と契約

出力の高さを $H$ として時間・返値領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
