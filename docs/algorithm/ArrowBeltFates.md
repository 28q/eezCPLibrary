---
title: 全開始セルからベルトの出口または巡回入口を求める
documentation_of: ../../daily/algorithm/ArrowBeltFates.hpp
---

各セルの矢印に従って毎回1セルだけ上下左右に運ばれる。全ての開始位置について、盤外に出る直前のセルか最初に入る閉路セル、そのセルまでの歩数と周期を求める。

## API

`arrow_belt_fates(g)`。文字は URDL。盤外に向くセルでは移動前に終了する。閉路上のセルを起点にすると入口は自身、歩数0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ArrowBeltFates.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=arrow_belt_fates({"RRD","ULL"});
    assert(a[0][0].period==6&&a[0][0].distance==0);
}
~~~
{% endraw %}

## 正当性

未処理セルから矢印をたどって経路に通し番号を付ける。盤外なら末尾を終了セル、今回の経路内で再訪ならその区間を一つの閉路と決定する。既知のセルに出た場合も含め、それより手前を逆順に後続の結果から埋められる。

## 計算量・制約

時間・領域 $O(HW)$。幅0は行数 $H$ に比例。
