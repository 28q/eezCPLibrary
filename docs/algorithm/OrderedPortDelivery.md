---
title: 順序固定要素の容量・距離制約付き最小移動費用
documentation_of: ../../daily/algorithm/OrderedPortDelivery.hpp
---

## 問題

箱の行き先と重さが順に与えられる。個数・総重量の上限を守って連続する箱を積み、順に配送して倉庫へ戻るとき、移動区間数の最小値を求める。

## API

`ordered_port_delivery(ports,weights,max_boxes,max_weight)` は最少移動区間数・各便の箱の範囲を返す。

同じ港で連続して降ろす箱には移動を課さない。どの港間の移動も1、倉庫の出発と帰還も各1。ports の番号は任意で倉庫とは別。1箱も運べない場合は nullopt（空入力は0）。

## 計算量

$N$ は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

1便の費用は 2 と、便内で隣り合う港が変わる回数の和。港変更数の累積和で区間費用を分離すると、DPは実行可能な左端の区間最小値を取るだけになる。左端は重量と個数の2条件で右へしか動かず、単調キューで全遷移を線形に処理する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedPortDelivery.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> port{2,2,3}; std::vector<std::uint64_t> w{2,1,2};
    auto s=ordered_port_delivery(port,w,3,5);assert(s && s->legs==3);
}
~~~
{% endraw %}
