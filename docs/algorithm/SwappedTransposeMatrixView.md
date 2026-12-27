---
title: 行交換・列交換・転置を受ける行列の現在座標と元座標を相互変換する
documentation_of: ../../daily/algorithm/SwappedTransposeMatrixView.hpp
---

長方形行列に行交換・列交換・転置を順次適用する。全セルを動かさず、指定の現在セルがどの元セルか、また元セルが今どこにあるかを求める。

## API

`SwappedTransposeMatrixView(h,w)` に対し `swap_rows(i,j),swap_cols(i,j),transpose()` を行う。`original(cell),current(cell)` は互いの逆。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SwappedTransposeMatrixView.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    SwappedTransposeMatrixView z(2,3); z.swap_cols(0,2); z.transpose();
    Cell p{0,1}; assert(z.current(z.original(p))==p);
}
~~~
{% endraw %}

## 正当性

二つの元の軸に個別の順列とその逆を持つ。交換は該当軸で二要素とその逆写像だけを更新し、転置は表示する二軸の順を反転する。

## 計算量・制約

構築は時間・空間 $O(H+W)$、各操作は $O(1)$。
