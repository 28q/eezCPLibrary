---
title: 周期的に流れる吹雪の谷を待機も使って最速で横断する
documentation_of: ../../daily/algorithm/PeriodicBlizzardCrossing.hpp
---

外周が壁で上辺と下辺に通用口が一つずつある長方形を与える。内部の上下左右の風は毎分一歩進み内壁で周期的に巻き戻る。動いた後の風と重ならず、待機または四近傍移動で反対側へ渡る最短時刻を求める。

## API

`periodic_blizzard_crossing(valley,start_time=0,reverse=false,state_limit=20000000)`。内部に固定壁なし。逆向きにも渡れる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicBlizzardCrossing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=periodic_blizzard_crossing({"#.#","#.#","#.#"}); assert(t==2);
}
~~~
{% endraw %}

## 正当性

横風・縦風の周期の最小公倍数だけで環境が戻る。次の時刻の風の有無を、それぞれの向きについて初期位置へ巻き戻して調べ、(セル,時刻の位相)をBFSする。2つの通用口は常に安全で、待機も辺に含む。

## 計算量・制約

内側の高さ・幅を $H,W$、$P=\mathrm{lcm}(H,W)$ として時間・空間ともに $O(PHW)$。状態上限を超えれば例外。
