---
title: 部分木ごとの単価で二色積荷を目標配置へ並べ替える
documentation_of: ../../daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp
---

## 問題

各駅の二値の積荷と目標値、根付き木の駅単価がある。ある駅の部分木内から任意個の荷を選び、個数にその駅の単価を掛けた費用で並べ替えるときの最小費用を求める。

## API

`BinaryCargoSubtreeReshuffleCost::solve(parent, price, before, after)` は `optional<uint64_t>`。配置は各駅 0/1、単価は非負 32 bit。入力は同じ長さの配列。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

逆向きの誤配置一組は、その共通祖先のうち最安の場所で二点を交換できる。任意の部分置換は、動いたゼロと一を対応させても余計に費用を使わない。各点の単価を祖先上の最小単価に置くと子へ進むほど高くならない。部分木の中でできる組は先に対応させても上のより安い選択を失わないので、子から未対応個数を合算して解ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,0}, a{0,1,0}, b{0,0,1};
    assert(BinaryCargoSubtreeReshuffleCost::solve(p,std::vector<std::uint32_t>{4,1,2},a,b)==8);
}
~~~
{% endraw %}
