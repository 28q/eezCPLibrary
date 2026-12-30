---
title: 高々 K 点を削除する区分一定コストの最小積分値
documentation_of: ../../daily/algorithm/RoadSignRemoval.hpp
---

## 問題

各標識の座標と、その先の単位距離当たり所要時間から、高々 K 枚の途中標識を撤去したときの最短走行時間を求める。

## API

`road_sign_removal(pos,minutes,length,k,budget=10000000)` は最短時間と残す元標識番号列を返す。

先頭標識は座標0で撤去不可。標識は厳密昇順、終点は最後の標識より先。

## 計算量

N は標識数、K は撤去枠。 時間 $O(N(K+1)^2)$、領域 $O(N(K+1))$。

## なぜ正しいか

連続して残る二つの標識を決めれば、その間の撤去数と区間全体の所要時間が決まる。最後に残した位置と使用撤去数のDPで全候補を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadSignRemoval.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=road_sign_removal(std::vector<int>{0,5},std::vector<std::uint32_t>{1,9},10,1); assert(a.time==10);
}
~~~
{% endraw %}
