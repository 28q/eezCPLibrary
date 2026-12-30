---
title: 中心と両隣のビット反転による最小費用変換（禁止添字あり）
documentation_of: ../../daily/algorithm/ClippedLightsOutLine.hpp
---

直線状の二値列 $P,Q$ が与えられる。許可された添字 $i$ を選び、$i$ と存在する両隣のビットを一斉に反転する。添字別の操作費用が与えられたとき、$P$ を $Q$ にする最小費用を求める。

## API

`eez::daily::clipped_lights_out_line(p,q,price)`

price[i] は非負の費用。−1 は使用不可であり、−2 以下は不正。端のスイッチの効果は列外に回り込まない。非二値・長さ違い・不正価格・到達不能は `std::nullopt`。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ClippedLightsOutLine.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0}, q{1,1,1}, price{1,7,1};
    auto a=clipped_lights_out_line(p,q,price);
    assert(a && a->cost==7 && a->centers.size()==1);
}
~~~

## 成立する理由

先頭スイッチを押すかだけ仮定する。左から順に位置 $i$ を目標へ合わせるには、次に $i+1$ を押すかが一意に決まる。終端の外側のスイッチを押さずに済む候補だけ残す。費用が非負なので一つのスイッチを二度押す必要はない。故障位置を除いた二候補の安い方が最適。
