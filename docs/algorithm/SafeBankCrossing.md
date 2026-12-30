---
title: 二種の個数不等式を保つ容量付き二群間移送の最少回数
documentation_of: ../../daily/algorithm/SafeBankCrossing.hpp
---

## 問題

2種の人数 $A,B$ と船の定員が与えられる。どの岸も「Aが0人、またはAがB以上」を満たすまま、全員を対岸に渡す最少の乗船手順を求める。

## API

`safe_bank_crossing(a,b,capacity,max_states=200000)` は最少渡航回数・各回の2種の乗船人数を返す。

初期位置は全員と船が左岸。船は空で移動できず、自動の空船帰還もない。制約は岸に課し船内には課さない。満たさない初期配置や到達不能なら nullopt。状態数上限超過は length_error。

## 計算量

$C$ は船の定員、$A,B$ は各人数。 時間 $O((A+1)(B+1)(C+1)^2)$、領域 $O((A+1)(B+1))$。

## なぜ正しいか

左岸の2種の残人数と船の岸があれば右岸の人数も確定する。定員内の全ての非空の乗船組を列挙し、到着後に両岸が安全な遷移だけを残して幅優先探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SafeBankCrossing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=safe_bank_crossing(3,3,2);assert(p && p->size()==11);
}
~~~
{% endraw %}
