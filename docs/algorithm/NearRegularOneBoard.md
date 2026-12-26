---
title: 行和と列和のばらつきが最小の配置を構成する
documentation_of: ../../daily/algorithm/NearRegularOneBoard.hpp
---

一辺 N の二値盤にちょうど K 個の1を置き、行和の範囲の二乗と列和の範囲の二乗の和を最小にする盤を求める。

## API

`near_regular_one_board(n,k)` は `{score, board}` を返す。$0\le K\le N^2$、$N\ge1$。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NearRegularOneBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [score,g]=near_regular_one_board(3,4); assert(score==2 && g.size()==3);
}
~~~
{% endraw %}

## 正当性

巡回対角線を一本埋めると、全行・全列に1個ずつ加わる。最後の部分対角線の寄与は各行・各列で0か1。N が K を割らないときはどちらの範囲も少なくとも1なので最適。

## 計算量・制約

出力を含め時間・空間 $O(N^2)$。
