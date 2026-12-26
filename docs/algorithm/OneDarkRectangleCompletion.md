---
title: 未確定セルを埋めて黒領域を一つの長方形にする
documentation_of: ../../daily/algorithm/OneDarkRectangleCompletion.hpp
---

黒・白・未確定の長方形盤に対し、既知の色を保って未確定セルを塗り、黒セル全体がちょうど一つの非空な長方形になるかを判定する。可能なら面積最小の一例を求める。

## API

`one_dark_rectangle_completion(g)`。黒は `#`、白は `.`、未確定は `?`。返り値 `DarkRect{top,left,bottom,right}`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OneDarkRectangleCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=one_dark_rectangle_completion({"#?","?#"});
    assert(r&&r->bottom==2&&r->right==2);
}
~~~
{% endraw %}

## 正当性

黒指定があれば、それらの外接長方形をすべて黒にすることが必要。内部に白指定が無ければその外接長方形そのものが十分で最小。黒指定が無ければ任意の未確定セルを一つだけ黒にすればよい。

## 計算量・制約

時間 $O(HW)$、追加領域 $O(1)$。幅0では形状検査に $O(H)$。
