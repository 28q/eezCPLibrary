---
title: 待ち客を載せる観覧車の利益が最大になる運転回数
documentation_of: ../../daily/algorithm/WheelLastProfitableTurn.hpp
---

## 問題

各回の到着客・定員・運賃・運転費を与え、先頭から連続して営業して累積利益が最大になる停止時点。

## API

`best_wheel_turn(arrivals,capacity,fare,cost)` は `(int64_t純利益,uint64_t運転回数)`。到着客・定員・乗車料金・一回の経費は `uint32_t`。一度も回さない選択を許し、同率は最小回数。収益が `int64_t` 範囲に収まらない場合は `overflow_error`。

## 計算量

$N$ を到着回数とし、時間 $O(N)$、空間 $O(1)$。最後の到着以降は残り客の満席回をまとめて処理する。

## なぜ正しいか

停止時点を決めたら、毎回乗せられるだけ乗せるのが最善。到着中は全停止時点を比較する。それ以後の満席回は毎回同じ純利益変化なので、その区間の両端と最後の端数回だけを調べればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WheelLastProfitableTurn.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{8,3};auto x=best_wheel_turn(a,4,5,6);
    assert(x.first==37 && x.second==3);
}
~~~
{% endraw %}
