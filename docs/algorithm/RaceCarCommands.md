---
title: 位置に速度加算し速度を倍増・単位速度へ反転する最短命令列
documentation_of: ../../daily/algorithm/RaceCarCommands.hpp
---

## 問題

座標0・速度+1の車で、速度分進んで倍速にする A、向きを反転して単位速度に戻す R だけで目標へ着く最短命令列を求める。

## API

`race_car_commands(target,bound=200000)` は最短コマンド文字列を返す。

非負整数目標。指定上限または200万を超えれば length_error。速度だけ反転する操作ではない。

## 計算量

T は目標座標。 時間 $O(T\log(T+2))$、領域 $O(T)$。

## なぜ正しいか

連続 k 回の加速で位置は 2^k−1。目標を初めて越す桁で反転して残りを鏡映する候補と、一つ前の桁で反転して短く戻り再び反転する候補を比較する標準の距離DPを用いる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RaceCarCommands.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=race_car_commands(3); assert(s=="AA");
}
~~~
{% endraw %}
