---
title: 三列の指定源による距離制約付き同時削除の最大削除数
documentation_of: ../../daily/algorithm/DescendingTokenCollectors.hpp
---

盤面の最下行の一つ下に三つの回収点を異なる列に置く。各手で距離上限以内の最寄りのコマを同時回収し、残りが一行落ちる。回収できるコマの最大数を求める。

## API

`descending_token_collectors(board, radius)`。1 はコマ。距離はマンハッタン距離、同距離なら左の列。同一コマは1個に数える。幅3以上、各辺20以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DescendingTokenCollectors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=descending_token_collectors({"111"},1); assert(a.count==3);
}
~~~
{% endraw %}

## 正当性

回収点の三列を全列挙する。回収判定には全て同じ盤を用い、三点の選択が揃ってから除去する。経過手数だけ回収線を上げればコマを物理的に落とす必要はない。

## 計算量・制約

時間 $O(\binom W3 H^2W)$、空間 $O(HW)$。
