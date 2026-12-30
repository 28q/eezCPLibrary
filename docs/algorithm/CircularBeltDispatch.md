---
title: 循環列の回転と削除による指定順列の取得
documentation_of: ../../daily/algorithm/CircularBeltDispatch.hpp
---

## 問題

異なる番号の荷物が円形に並ぶ。ベルトを左右へ1つずつ回して先頭を取り出し、全荷物を $Q$ の順に取り出す最少回転数を求める。

## API

`circular_belt_dispatch(p,q)` は最少回転数・各取り出し前の符号付き回転量を返す。

取り出し後は元の円周順で次の荷物が先頭となる。正は現在先頭を末尾へ送る回転、負は逆方向。取り出し自体は回転に数えない。

車両番号は各列内で相異なること。長さまたは番号集合の不一致は `nullopt`。

## 計算量

$N$ は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

対象の現在順位をFenwick木で求め、生存数を法とする前後の距離の小さい方を選ぶ。どちら向きに到達しても取り出した後の円順と先頭が同じなので、各回の局所最短は全体最短でもある。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularBeltDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,3,4}, q{4,2,3,1};
    auto s=circular_belt_dispatch(p,q); assert(s && s->rotations==2);
}
~~~
{% endraw %}
