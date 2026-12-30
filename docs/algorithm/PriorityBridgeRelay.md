---
title: 優先条件付き排他資源を往復するタスクの最終完了時刻
documentation_of: ../../daily/algorithm/PriorityBridgeRelay.hpp
---

## 問題

左岸の作業員が右岸で箱を受け取り、左岸へ運ぶ。橋は一度に1人で、右岸待ち優先、同じ岸なら往復の通行時間の和が長い人・番号が大きい人の順とする。最後の箱が左岸へ着く時刻を求める。

## API

`priority_bridge_relay(boxes,workers)` は到着時刻・通行した作業員と方向の記録を返す。

各 worker は (往路,荷積み,復路,荷下ろし)。荷積み・荷下ろしは橋外で並行。crossings の bool は荷物を持って左岸に戻るときだけ true。最後の荷下ろし完了ではなく橋を渡り終えた時刻。

## 計算量

$B$ は箱数、$K$ は作業員数。 時間 $O((B+K)\log(K+1))$、領域 $O(B+K)$。

## なぜ正しいか

各岸の待機列を優先順位ヒープで、席を離れて作業中の人を完了時刻ヒープで管理する。橋が空いたらその時刻以下に作業を終えた全員を待機列へ移してから選ぶ。渡れる人がいないときだけ次の完了時刻まで進めれば、毎時刻の逐次シミュレーションと一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PriorityBridgeRelay.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<BridgeCarrier> w{BridgeCarrier{2,3,4,5}};auto s=priority_bridge_relay(1,w);
    assert(s && s->final_arrival==9);
}
~~~
{% endraw %}
