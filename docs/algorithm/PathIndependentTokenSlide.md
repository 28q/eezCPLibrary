---
title: 独立集合を保つ隣接頂点へのトークンスライド
documentation_of: ../../daily/algorithm/PathIndependentTokenSlide.hpp
---

## 問題

道上の独立集合 $P,Q$ が与えられる。駒を隣へ1マスずつ動かし、途中も常に独立集合を保って $Q$ を作る最小回数を求める。

## API

`path_independent_token_slide(occupied,target)` は最小回数・同じ駒の連続移動をまとめた手順を返す。

各配置は0/1配列（1 が駒）。初期または目標が独立集合でなければ invalid_argument。個数違いなら nullopt。runs の (u,v) は u の駒を v まで1辺ずつ移す。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

駒の追い越しはできず、左から同順位の駒の距離の和が下界。左へ移す駒を左から、残りの右へ移す駒を右から処理すると、進行方向の隣の駒は常に目標間隔以上だけ先にいるか、現在地から遠ざかる側にある。全ての中間状態が独立で下界を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PathIndependentTokenSlide.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,1,0,0}, q{0,1,0,0,1};
    auto plan=path_independent_token_slide(p,q);
    assert(plan && plan->moves==3);
}
~~~
{% endraw %}
