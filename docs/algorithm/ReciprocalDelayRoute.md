---
title: 辺移動時間 c+floor(d/(t+1)) の最早到着経路
documentation_of: ../../daily/algorithm/ReciprocalDelayRoute.hpp
---

## 問題

有向道を整数時刻 $t$ に発つと $c+\lfloor d/(t+1)\rfloor$ 時間かかる。各頂点で自由に待機できるとき、指定始点から各地点への最早到着時刻を求める。

対応する競技問題: [ABC204E](https://atcoder.jp/contests/abc204/tasks/abc204_e)。

## API

`reciprocal_delay_arrival(n,arcs,source,start=0)` は各駅の最早時刻、到達不能なら −1 を返す。各辺 `ReciprocalDelayArc{from,to,base,delay}` は有向で費用係数は非負の符号付き32ビット。`start` は非負の32ビット時刻。距離は符号付き64ビット。

## 計算量

$N$ 頂点、$M$ 辺に対し $O(N+M\log M)$ 時間、$O(N+M)$ 領域（整数は固定長）。

## なぜ正しいか

$x=t+1$ とし $k=\lfloor\sqrt d\rfloor$ とする。$x<k$ では $d/(x(x+1))\ge1$ なので $x+\lfloor d/x\rfloor$ は増えず、$x>k$ では差が1未満なので減らない。よって今すぐと $x=k,k+1$ のうち実行可能な候補を比較すればよい。早く着けば遅い到着を待って再現できるため Dijkstra 法の確定順が成り立つ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ReciprocalDelayRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<ReciprocalDelayArc> a{{0,1,2,3}};
    assert(reciprocal_delay_arrival(2,a,0)[1]==4);
}
~~~
{% endraw %}
