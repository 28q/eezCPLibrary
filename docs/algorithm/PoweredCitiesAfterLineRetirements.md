---
title: 辺の逐次削除後に指定頂点集合と連結する一般頂点数
documentation_of: ../../daily/algorithm/PoweredCitiesAfterLineRetirements.hpp
---

## 問題

複数の発電所と都市を結ぶ線を指定順に撤去する。各回の後でいずれかの発電所と連結した都市数を求める。

## API

`counts(cities,plants,edges,removals)`。0 ～ `cities-1` は都市、以降は発電所。撤去する辺番号は相異なる。

## 計算量

時間 $O((N+M+Q)\alpha(N))$、空間 $O(N+M+Q)$。

## なぜ正しいか

発電所を仮想頂点にまとめると、その成分に含まれる都市だけが受電する。全撤去後の状態から逆順に辺を戻し、各復旧直前の仮想成分の大きさを記録する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PoweredCitiesAfterLineRetirements.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((PoweredCitiesAfterLineRetirements::counts(2,1,{{2,0},{0,1}},{1,0})==std::vector<int>{1,0}));
}
~~~
{% endraw %}
