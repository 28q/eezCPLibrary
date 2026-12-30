---
title: 隣接指定要素数・空き近傍数・座標順で決める逐次格子配置
documentation_of: ../../daily/algorithm/PreferenceClassSeating.hpp
---

N×Nの教室に生徒を指定順に座らせる。各生徒は(1)上下左右に好きな人が多い、(2)上下左右に空席が多い、(3)行、列が小さい、の優先順で空席を選ぶ。最後の座席と満足度を求める。

## API

`preference_class_seating(n,order,liked)`。IDは0..N²−1の順列。好きなIDは各0..4個で重複なし。最終的に好きな隣人数が0,1,2,3,4なら点数は0,1,10,100,1000。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PreferenceClassSeating.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=preference_class_seating(1,{0},{{}});
    assert(p.score==0 && p.seats[0][0]==0);
}
~~~
{% endraw %}

## 正当性

配置時の盤のみを読み、着席済みの好きな人の個数と、その時点の空き近傍数を比較する。行優先走査で同点を更新しなければ座標タイブレークも一致する。点数は全員配置後に改めて数える。

## 計算量・制約

$S=N^2$ として時間 $O(S^2)$、領域 $O(S)$。
