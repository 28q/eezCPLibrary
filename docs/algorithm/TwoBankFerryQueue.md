---
title: 容量・時刻付き二つのFIFO列の交互移送の到着時刻
documentation_of: ../../daily/algorithm/TwoBankFerryQueue.hpp
---

## 問題

両岸の車の到着時刻、定員と片道時間に対し、船の規則を適用した各車の対岸到着時刻を求める。

## API

`two_bank_ferry_queue(arrival,capacity,crossing)` は元の車番号順の対岸到着時刻を返す。

左岸0から出発。同岸で待つ車を先着順に積み、対岸だけに車がいれば空で移動。両方空なら次の到着まで待つ。時刻は64ビット、超過は例外。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

待機終了・出航・到着の各時点で両岸の先頭が次のイベントを決める。空荷の渡航の直後には必ず有客便がある。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoBankFerryQueue.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=two_bank_ferry_queue(std::vector<std::pair<std::uint64_t,int>>{ {0,1} },2,5); assert(t[0]==10);
}
~~~
{% endraw %}
