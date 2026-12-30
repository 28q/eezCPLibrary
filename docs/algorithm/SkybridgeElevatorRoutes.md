---
title: 部分高さ区間の垂直移動を許す多層完全グラフ最短距離照会
documentation_of: ../../daily/algorithm/SkybridgeElevatorRoutes.hpp
---

## 問題

同じ階なら各建物間は1分で移動可能。一部の縦区間だけを階差分の時間で昇降する設備を与え、多数の始終点対に答える。

## API

`SkybridgeElevatorRoutes(buildings,lifts)` を構築し、`travel(a,y,b,w)` で照会する。`LiftSpan{building,low,high}` は閉区間、階は `int32_t`、建物は 0 始まり。行けなければ `nullopt`。

## 計算量

建物数 $N$、設備数 $M$ に対し前処理の時間・空間 $O(N+M\log(M+1))$、照会時間 $O(\log(M+2))$。

## なぜ正しいか

同じ建物内で重なる設備は一つとして使える。低い出発階から直接届く上端を $x$、高い到着階へ直接届く下端を $y$ とする。昇降を単調にしてよいので、$x<y$ なら $x$ を含む全設備で最も高い上端を選ぶ貪欲法が乗り継ぐ設備数を最小化する。最初と最後の建物を使う分を除いた中間設備数を $k$ とすると、同一設備内で完結する場合以外は連絡橋が $k+1$ 回必要。上端から次の上端への写像を二進ダブリングする。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SkybridgeElevatorRoutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<LiftSpan> e{{0,0,3},{1,2,7},{2,6,10}};SkybridgeElevatorRoutes plan(3,e);
    assert(plan.travel(0,0,2,10)==12 && !plan.travel(0,0,1,11));
}
~~~
{% endraw %}
