---
title: 辺の入力順と重みがともに狭義増加する最長経路
documentation_of: ../../daily/algorithm/IncreasingTimeAndFareItinerary.hpp
---

## 問題

有向道路が順に利用可能になる。一つの道順の中で道路の登場番号・重みの両方が厳密に増える最大移動回数と道路列を求める。

## API

`IncreasingTimeAndFareItinerary::solve(n, edges)`。`Road{from,to,weight}`（重みは符号付き 64 bit）の入力順を時刻とし、0 始まりの辺番号列を返す。同じ駅の再訪可、同重みは連続できない。

## 計算量

時間 $O(N+M\log(M+1))$、空間 $O(N+M)$。

## なぜ正しいか

各駅で終わる経路から、重みがより小さく長さが同じ以上のものに負ける状態を捨てる。非劣状態の長さは重みとともに増えるため、新辺より軽い最後の状態だけを延ばせばよい。重い側の支配された状態は一度だけ削除され、復元用の親は別配列に残る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IncreasingTimeAndFareItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=IncreasingTimeAndFareItinerary;
    const std::vector<P::Road> e{{0,1,5},{1,2,5},{1,0,8}};
    assert((P::solve(3,e)==std::vector<int>{0,2}));
}
~~~
{% endraw %}
