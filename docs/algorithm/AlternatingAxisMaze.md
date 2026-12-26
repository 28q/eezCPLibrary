---
title: 縦と横の移動を交互に行う最短路
documentation_of: ../../daily/algorithm/AlternatingAxisMaze.hpp
---

壁付き格子で縦移動と横移動を厳密に交互に行う。最初はどちらでもよい場合に、指定点間の最短経路を求める。

## API

`alternating_axis_maze(g,start,goal)`。床 `.`、壁 `#`。始点と終点を含むセル列を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingAxisMaze.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=alternating_axis_maze({"...","..."},{0,0},{1,2});
    assert(p&&p->size()==4);
}
~~~
{% endraw %}

## 正当性

状態に次に使う軸を加え、実際にその軸で1マス進んだら状態の軸を反転する。合法経路と拡張グラフ上の経路が対応する。両方の初期軸から同時にBFSすると初期の選択も最適化される。

## 計算量・制約

時間・領域 $O(HW)$。床数は $2^{30}-1$ 以下。
