---
title: 面積上限ごとの長方形最大和を前計算する
documentation_of: ../../daily/algorithm/AreaCappedRectangleLedger.hpp
---

符号付き整数の盤に対し、面積が P 以下の空でない長方形の総和の最大値を多数の P について求める。

## API

`AreaCappedRectangleLedger(a)`、`best(p)`。辺長100以下。上限は非負で盤面より大きくてもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AreaCappedRectangleLedger.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    AreaCappedRectangleLedger a({{-3,8},{4,2}}); assert(a.best(2)==10);
}
~~~
{% endraw %}

## 正当性

二次元累積和で各長方形の和を求め、面積がちょうど等しいものの最大をバケット化する。その接頭最大を取れば面積以下の最適値になる。

## 計算量・制約

構築時間 $O(H^2W^2)$、空間 $O(HW)$、問い合わせ $O(1)$。
