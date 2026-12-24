---
title: 2車線の甲板へ到着順に積める最大台数
documentation_of: ../../daily/algorithm/TwoLaneFerryLoading.hpp
---

## 問題

各車の長さと左右2本の甲板の長さが与えられる。順番を飛ばさず、各車をどちらかに積むとき、積載できる最長の接頭辞を求める。

## API

`two_lane_ferry_loading(cars,left,right)` は最長接頭辞の長さと各車の左右の配置を返す。

返り値は L/R の文字列で、長さが積載台数。車長は正、左右の甲板長は非負の int。長さを離散単位に直して使う擬多項式DPで、甲板長が大きい問題には向かない。

## 計算量

$N$ は入力台数、$K$ は積載台数、$L$ は左甲板長。 時間 $O(N+(K+1)(L+1))$、領域 $O((K+1)(L+1))$。

## なぜ正しいか

何台まで載せたかと左の使用長を決めると、右の使用長は累積車長との差で決まる。次の車を左右へ置く両方を調べ、到達状態がなくなる直前の層から配置を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoLaneFerryLoading.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> cars{3,2,4,4};
    auto s=two_lane_ferry_loading(cars,5,4);assert(s.size()==3);
}
~~~
{% endraw %}
