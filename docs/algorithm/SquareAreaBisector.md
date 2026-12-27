---
title: 軸平行正方形の面積を二等分する最も低い水平線を求める
documentation_of: ../../daily/algorithm/SquareAreaBisector.hpp
---

軸平行正方形の集合から、上下に同じ面積が来る最小の高さを求める。重なりを1回だけ数える和集合と、重複して数える面積和を同じAPIで選べる。

## API

`square_area_bisector(squares,union_only)`。各要素は{x,y,side}、0≤x,y≤10⁹、1≤side≤10⁹、高々20万個、採用モードの総面積がint64に収まること。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareAreaBisector.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::array<int,3>> s{{0,0,2},{1,1,1}}; auto y=square_area_bisector(s,true); assert(y && y->base_y*y->denominator+y->numerator==y->denominator);
}
~~~
{% endraw %}

## 正当性

全ての底辺・上辺を下から順に処理すると、その間の水平帯で被覆幅は一定。重複ありなら活動中の辺長の総和、和集合なら座標圧縮区間木の被覆長を使う。面積累計が初めて半分に達する帯の中で一次式を解き、空白帯をまたぐときも最低の高さが得られる。

## 計算量・制約

正方形数を $N$ として時間 $O(N\log N)$、空間 $O(N)$。
