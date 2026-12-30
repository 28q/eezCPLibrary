---
title: 個数上限付き正方形による二値1セルの非重複完全被覆の最少個数
documentation_of: ../../daily/algorithm/StockedSquareCover.hpp
---

10×10以下の二値盤で、1..5の各辺長に有限の在庫がある。1セルちょうど全部を、0セルにかからず重ならない正方形紙で覆うときの最少枚数と貼り方を求める。

## API

`stocked_square_cover(target,stock)`。長さ5の stock の i 番が辺長 i+1 の枚数で各0..5。空目標なら空の貼り方に成功する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StockedSquareCover.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=stocked_square_cover({"11","11"},{1,1,0,0,0});
    assert(t&&t->size()==1 && (*t)[0].side==2);
}
~~~
{% endraw %}

## 正当性

最初の未被覆1セルを見つける。それを覆う次の紙の左上はこのセル以外にできない。上または左に広げれば、より早いセルに重複するか0セルを覆ってしまうためである。そこに合法な各辺長を置いて再帰し、得られた最短証人を保持する。

## 計算量・制約

枚数上限 $P=\sum stock_i\le25$、セル数 $S\le100$ とし、保守的な時間上界 $O(S5^P)$、領域 $O(S+P)$。
