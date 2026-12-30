---
title: 二つの四連結二値集合の積集合を指定する構成
documentation_of: ../../daily/algorithm/ConnectedInkIntersection.hpp
---

境界が白い二値盤 $P$ に対し、それぞれの黒マス集合が上下左右に連結で、黒マスの共通部分がちょうど $P$ となる二枚を構成する。

## API

`connected_ink_intersection(P)`（名前空間 `eez::daily::board`）

`'1'` が黒。両辺 3 以上、境界は全て `'0'` とする。それ以外は入力エラー。返値の `first` と `second` が二枚。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ConnectedInkIntersection.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto [a,b]=connected_ink_intersection({"000","010","000"}); assert(a[1][1]=='1' && b[1][1]=='1');
}
~~~
{% endraw %}

## 判定の根拠

赤の左端の背骨と偶数行の歯、青の右端と奇数行の歯で重ならない櫛を作る。内部の歯には上下に反対色の歯があるため、元の黒点を両側に足しても各色の連結性を壊さない。

## 計算量と契約

時間・返値領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
