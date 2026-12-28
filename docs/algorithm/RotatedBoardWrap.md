---
title: 回転した非重複長方形群を包む凸外枠の面積と充填率を求める
documentation_of: ../../daily/algorithm/RotatedBoardWrap.hpp
---

中心・幅・高さ・時計回り角度で与えた非重複の板を、角を結ぶ最小凸包で覆う。総板面積、包囲面積と面積充填率を返す。

## API

`rotated_board_wrap(boards)`。入力で正の幅・高さと非重複を仮定。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotatedBoardWrap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=rotated_board_wrap({{0,0,3,2,30}});assert(std::abs(z.utilization-1)<1e-10L);
}
~~~
{% endraw %}

## 正当性

板群の凸包はすべての角の凸包に等しい。時計回り回転で四隅を復元し単調鎖で凸包を得る。多角形面積と各板の面積和を比較する。

## 計算量・制約

板数 $N$ に対して時間 $O(N\log N)$、空間 $O(N)$。浮動小数。
