---
title: 4×4の指定セルをすべて囲む単純な格子多角形を数える
documentation_of: ../../daily/algorithm/MoatLayoutTable.hpp
---

4×4盤の必須セルに対し、すべての中心を内側に含み、格子辺だけからなる自己交差のない単一境界の領域数を求める。複数の必須集合への問い合わせもできる。

## API

`MoatLayoutTable t; t.count(bits)`。bits の k=4r+c ビットが必須セル。空指定も許し、空領域は数えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MoatLayoutTable.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    MoatLayoutTable t;
    assert(t.count(0xffffu)==1);
}
~~~
{% endraw %}

## 正当性

16ビットで領域を列挙する。内側が4連結で、外側セルがすべて外周と4連結なら穴も自己接触もない（局所的な対角接触は一方を分断する）。単純境界との対応は一対一。妥当マスクを上位集合和で集計する。

## 計算量・制約

前処理時間 $O(16\cdot 2^{16})$（16セルの連結判定にはビット伝播）、領域 $O(2^{16})$、問い合わせ $O(1)$。
