---
title: 異なる二点からの到達端が一致する位置対を数える
documentation_of: ../../daily/algorithm/TouchingSiteReaches.hpp
---

昇順の座標ごとに左向き・右向きの到達距離がある。左側の点の右端と右側の点の左端が一致する組の個数を求める。

## API

`eez::daily::touching_site_reaches(sites)`

右側の添字別の組数と全体の和を返す。 要素は {座標,左距離,右距離}。座標は非減少で距離は非負 int。同座標でも添字の順を使う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TouchingSiteReaches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=touching_site_reaches({ {0,0,1},{3,2,1},{5,1,0} }); assert(q.total==2);
}
~~~

## 成立する理由

一方の座標に右距離を足したものと、他方の座標から左距離を引いたものが同じかを調べればよい。通過済みの右端の頻度だけを保持し、同じ添字を組に含めない。

**関連問題：** [ABC166E](https://atcoder.jp/contests/abc166/tasks/abc166_e)
