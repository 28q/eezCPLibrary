---
title: 無限に反復する二値タイルの指定矩形にあるインク総量
documentation_of: ../../daily/algorithm/PeriodicInkRectangle.hpp
---

H×W の二値タイルを第1象限に縦横に繰り返す。与えた半開矩形に含まれる黒セル数を各クエリで求める。

## API

`PeriodicInkRectangle t(tile); t.count(top,left,bottom,right)`。座標は0以上で 10^9+1 以下。黒は1。高さまたは幅が0のクエリは0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicInkRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    PeriodicInkRectangle t({"10","01"});
    assert(t.count(0,0,3,3)==5);
}
~~~
{% endraw %}

## 正当性

原点からの矩形は完全タイルの格子と右・下の端片と隅の4項に分かれる。元のタイルの2次元累積和で各端片を定数時間に求め、原点矩形の4項の包除で指定矩形を取り出す。

## 計算量・制約

前処理時間・領域 $O(HW)$、1問い合わせ $O(1)$。
