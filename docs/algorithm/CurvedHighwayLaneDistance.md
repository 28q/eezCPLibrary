---
title: カーブの内外差と直線の余裕を考えた最短走行距離
documentation_of: ../../daily/algorithm/CurvedHighwayLaneDistance.hpp
---

## 問題

直線とカーブを交互に走る多車線道路で、車線変更に必要な直進距離と追加距離が与えられる。両端の指定車線をつなぐ最短走行距離を求める。

## API

`minimum(m,length,curve,k,r,first,last)`。車線番号は 0 始まり、曲線長は `stretch+slope*(lane+1)`。直線で隣車線へ移るには $k$ だけ進み追加 $r$ を払う。曲線長は非負。$N,M\le10^5$、各係数の絶対値は $10^6$ 以下。到達不能は `nullopt`。

## 計算量

時間 $O(NM)$、補助空間 $O(M)$。

## なぜ正しいか

直線長 $l$ における車線差は $\lfloor l/k\rfloor$ 以内、費用は $l+r|i-j|$。前の位置 $j$ が左にある場合は $dp[j]-rj$、右なら $dp[j]+rj$ の区間最小を用いる。単調キューで両向きに一走査し、その先にあるカーブの車線別費用を加える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CurvedHighwayLaneDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using H=CurvedHighwayLaneDistance;
    assert(H::minimum(3,{10,10},{{9,-2}},5,1,0,0)==27);
}
~~~
{% endraw %}
