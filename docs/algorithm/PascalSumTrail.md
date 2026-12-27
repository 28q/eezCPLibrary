---
title: 二項係数の和を指定したパスカル三角形の自己回避路
documentation_of: ../../daily/algorithm/PascalSumTrail.hpp
---

整数 N に対し、パスカル三角形の頂点から隣接6方向に進み、同じマスを二度使わず、通る二項係数の総和が N となる500マス以内の道を構成する。

## API

`pascal_sum_trail(n)`。1≤N≤10⁹。最短性は要求しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PascalSumTrail.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=pascal_sum_trail(1000000000); assert((p.front()==Cell{0,0}) && p.size()<=500);
}
~~~
{% endraw %}

## 正当性

最初の30行では N−30 のビットが立つ行だけ横断し、それ以外は端を1マス通る。第 r 行の横断和は2ʳ、非横断は1である。横断行の個数だけ最後に端を足すと合計が N になり、隣接と再訪禁止を保つ。

## 計算量・制約

出力長 $L$ として時間 $O(L)$、出力を除く空間 $O(1)$。長さは最大 $1+\cdots+30+30=495$。
