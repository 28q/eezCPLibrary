---
title: 重み容量付き FIFO 並行処理の最早完了時刻
documentation_of: ../../daily/algorithm/WeightLimitedBridgeQueue.hpp
---

## 問題

重量の列、橋に乗ってから出るまでの一定時間、橋上の総重量制限に対し、順序を保って各車の退出をできるだけ早くする。

## API

`weight_limited_bridge_queue(weights,duration,load_limit)` は全車の最早退出時刻列、単体でも重すぎる車があれば `nullopt`を返す。

時刻0から毎整数時刻に高々1台が進入。退出は同時刻の進入より先。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

先頭車が最早時刻に入ればその車の退出を遅らせず、後続車の重量制約をより早く解放する。重量超過中は次の退出まで時刻を飛ばせる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WeightLimitedBridgeQueue.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=weight_limited_bridge_queue(std::vector<std::uint32_t>{7,4,5},2,10); assert(t && t->back()==5);
}
~~~
{% endraw %}
