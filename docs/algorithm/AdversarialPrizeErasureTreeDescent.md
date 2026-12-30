---
title: 各手に敵対的な頂点報酬削除がある根付き木の最大保証下降得点
documentation_of: ../../daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp
---

## 問題

根から子へ一歩進む前に、相手が任意の非根頂点の報酬を一つ消す。移動後にいつでも停止できるとき、保証できる最大報酬を求める。

## API

`adversarial_prize_erasure_tree_descent(parent, prize)`。$N\ge2$、非負報酬、根はダミー値 0。消去済み地点を再指定してもよい。

## 計算量

時間 $O(N\log N)$、補助空間 $O(N)$。

## なぜ正しいか

目標点以上の報酬を印とする。$f(v)$ を、そこへ入る時点で停止による勝利を許さず、以後も阻止できるようにするため事前に消しておく最少印数とする。自分の印は前もって消す必要がある。子を選ぶ前に相手がさらに一回消せるので、全ての子で必要な消去合計から一つ分を差し引ける。この下限は、その一手以外を各子の最適配置どおり事前消去すれば達成できる。根で事前消去が一つでも必要なら目標を保証できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(adversarial_prize_erasure_tree_descent({-1,0,0},{0,3,7})==3);
}
~~~
{% endraw %}
