---
title: 途中の駅番号が巨大になる二分木移動の終点整理
documentation_of: ../../daily/algorithm/ImplicitBinaryStationNavigation.hpp
---

## 問題

駅 x の左右の子を 2x,2x+1 とする無限木上で、親・左・右への指示列を実行した終点を求める。

## API

`ImplicitBinaryStationNavigation::finish(start, moves)`。根は1、`U` は親、`L/R` は子を示す。根から上に出る、または未知の指示の場合は例外。最終駅が64 bitに収まらないときのみ `overflow_error`。

## 計算量

時間・空間 $O(\lvert S\rvert)$。

## なぜ正しいか

未相殺の子への移動に続く親への移動は、直前の子移動の逆である。子方向だけのスタックとして保持し、空のときに限って元の番号を親に移す。最後に残った子方向だけが終点の二進表現の接尾辞になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ImplicitBinaryStationNavigation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(ImplicitBinaryStationNavigation::finish(2,"URL")==6);
    assert(ImplicitBinaryStationNavigation::finish(1,std::string(100,'R')+std::string(100,'U'))==1);
}
~~~
{% endraw %}
