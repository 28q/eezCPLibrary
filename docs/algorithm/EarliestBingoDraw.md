---
title: セルの逐次マークで行・列・対角線が初めて全選択となる時刻
documentation_of: ../../daily/algorithm/EarliestBingoDraw.hpp
---

空の正方形盤に指定されたセルを順にマークする。横一列、縦一列または盤を貫く2本の対角線のいずれかが初めて全マークとなる時刻と、その時点で完成した線を求める。

## API

`earliest_bingo_draw(n,draws)`。同じセルを再度引いた場合は無変更。線の種類は R,C,D,A（行、列、主、副対角）。行列の番号は0始まり。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EarliestBingoDraw.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=earliest_bingo_draw(2,{{0,1},{0,1},{1,0}});
    assert(x&&x->turn==3&&x->lines[0].first=='A');
}
~~~
{% endraw %}

## 正当性

行・列と2対角のマーク数を維持し、各手で新しく埋まったセルの属す線だけを増やす。初めて数が辺長になった手以前に完成線はない。

## 計算量・制約

$D$ 手の時間 $O(N^2+D)$、領域 $O(N^2)$。
