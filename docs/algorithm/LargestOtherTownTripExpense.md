---
title: 自駅以外を目的地とした最大旅行費を全駅から求める
documentation_of: ../../daily/algorithm/LargestOtherTownTripExpense.hpp
---

## 問題

距離付き木と駅別の訪問料に対し、各駅から別の駅を一つ訪ねるとき、行程距離と目的駅の訪問料を足した最大値とその駅を求める。

## API

`largest_other_town_trip_expense(parent,length,fee)`。`length[v]` は親からの非負辺長（根は無視）、`fee[v]` は訪問時だけ加わる非負料金。両者は 32 bit。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

まず各部分木で最も高い「下り距離 + 訪問料」を子から計算する。親からは、その子の枝を除く最良候補を渡す。同じ子に戻らないよう所属枝の異なる上位二候補を保持する。出発駅自身は最終回答に含めず、別の駅への引継ぎには含める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LargestOtherTownTripExpense.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=largest_other_town_trip_expense({-1,0,0},{0,2,5},{20,1,1});
    assert(q[0]->first==6 && q[1]->first==22 && q[2]->second==0);
}
~~~
{% endraw %}
