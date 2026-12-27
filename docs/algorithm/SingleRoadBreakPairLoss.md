---
title: 一本道路の通行止めで分かれる駅対を最大化
documentation_of: ../../daily/algorithm/SingleRoadBreakPairLoss.hpp
---

## 問題

無向連結道路網で道路を高々一本通行止めにする。互いに往来可能な駅対の残りを最小化し、道路番号を返す。

## API

`single_road_break_pair_loss(n,edges)`。無向・連結、$N\ge1$、並行辺・自己ループも許す。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

橋以外を一本閉じても到達性は変わらない。橋で 2 区域に分かれたとき、区域サイズを $s,N-s$ とすれば $s(N-s)$ 対だけ失われる。橋以外を縮約した木上で駅数の部分木和を計算し、全橋の積を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleRoadBreakPairLoss.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=single_road_break_pair_loss(4,{{0,1},{1,2},{2,3}});
    assert(r.first==2 && r.second==1);
}
~~~
{% endraw %}
