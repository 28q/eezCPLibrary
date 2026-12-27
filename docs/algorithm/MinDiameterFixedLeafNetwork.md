---
title: 葉の駅数を指定して直径が最小の木状網をつくる
documentation_of: ../../daily/algorithm/MinDiameterFixedLeafNetwork.hpp
---

## 問題

駅数 $N$ と葉の数 $K$ が与えられる。葉がちょうど $K$ 駅である木のうち直径が最小のものを構成し、その直径を返す。

## API

`build(n, leaves)` は `{diameter,edges}`。$N\ge3$、$2\le K\le N-1$。辺集合は 0 始まり。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

中心から $K$ 本の長さが高々一しか違わない鎖を出す。直径は最長二鎖の和である。逆に直径 $2h$ の木では中心から全葉までの経路が全辺を覆い、辺数は $Kh$ 以下。直径 $2h+1$ なら中央辺の各側で深さが $h$ 以下なので辺数は $Kh+1$ 以下。均等鎖の直径より小さい候補はこの上限に反する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinDiameterFixedLeafNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=MinDiameterFixedLeafNetwork::build(5,3);
    assert(a.diameter==3 && a.edges.size()==4);
}
~~~
{% endraw %}
