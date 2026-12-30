---
title: 指定頂点が唯一の最遠点となる連結無向グラフ数
documentation_of: ../../daily/algorithm/UniqueFarthestRoadNetworks.hpp
---

## 問題

駅数 $N$ と正の法 $M$ が与えられる。駅 $0$ から見た唯一の最遠駅が駅 $N-1$ である単純連結無向グラフの個数を $M$ で割った余りを求める。

## API

`count(n, mod)` に $2\le N$ と正の 32 ビット符号付き法を渡す。頂点ラベルを区別する。法が合成数でも可。

## 計算量

時間 $O(N^3)$、空間 $O(N^2)$。

## なぜ正しいか

始点から距離順に層を付ける。直前層の大きさを $p$、次の層の大きさを $j$ とすると、直前層への辺は各頂点で空でないため $(2^p-1)^j$ 通り、層内は $2^{\binom j2}$ 通り。二つ以上離れた層には辺を張れない。未使用ラベルから中間層を順に選んだ後、指定終点を単独の最終層にすれば各グラフが一度だけ現れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniqueFarthestRoadNetworks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(UniqueFarthestRoadNetworks::count(3,100)==1);
    assert(UniqueFarthestRoadNetworks::count(2,1)==0);
}
~~~
{% endraw %}
