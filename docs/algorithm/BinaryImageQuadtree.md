---
title: 二値の正方形画像を一様四分木に圧縮・展開する
documentation_of: ../../daily/algorithm/BinaryImageQuadtree.hpp
---

一辺が2の冪の二値画像に対し、全域同色なら1文字、異なるなら左上・右上・左下・右下の4領域を再帰的に記す正規表現を構成する。また、辺長と括弧表現から画像を展開できる。

## API

`binary_image_quadtree(g)` と `expand_binary_image_quadtree(side,text)`。葉は `0,1`、内部節は `(abcd)`。展開時は余分な文字・不足・過深を拒否。一様な4葉を明示する冗長表記も展開できる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BinaryImageQuadtree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(binary_image_quadtree({"10","01"})=="(1001)");
    assert((expand_binary_image_quadtree(2,"(1001)")==Bits{"10","01"}));
}
~~~
{% endraw %}

## 正当性

各セルから1の個数の二次元累積和を構築する。各正方形の1の数が0または面積と等しければ一様な葉で、そうでなければ規定順の四分が唯一の正規表現を与える。展開は同じ境界を再帰的に四分し、葉の担当領域を塗る。

## 計算量・制約

1辺 $N$ で時間・領域 $O(N^2)$。展開は妥当な入力で時間 $O(N^2)$、出力以外に $O(\log N)$ 領域。
