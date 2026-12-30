---
title: 固定の前進・後退幅の交互移動による一次元到達路の最大得点
documentation_of: ../../daily/algorithm/AlternatingLotusLeaps.hpp
---

## 問題

沈む足場が並ぶ直線上で、初めに前後の跳躍幅を選び、交互に跳んで終点に到達するときの最大得点。

## API

`alternating_lotus_leaps(score)` は `LotusLeaps{score,forward,backward}` を返す。最低 2 枚、各得点は `int32_t`。始点・終点の得点は加えない。前後幅を固定して一度でも同じ足場・範囲外に降りる経路は不可。

## 計算量

時間 $O(N\log N)$、空間 $O(1)$。

## なぜ正しいか

一往復の純前進を $c=A-B$ とする。初回で終点に直行しない成功経路では $c>0$ で、$k$ 往復後の前進着地で終了する。このとき踏んだ中間位置は $jc,N-1-jc$（$1\le j\le k$）、$A=N-1-kc,B=A-c>0$。二列が重なるのは $c$ が $N-1$ を割り、$2k\ge(N-1)/c$ のときだけ。各 $c$ で条件内の部分和を追加更新する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingLotusLeaps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{0,4,2,8,0};auto r=alternating_lotus_leaps(a);
    assert(r.score==12 && r.forward==3 && r.backward==2);
}
~~~
{% endraw %}
