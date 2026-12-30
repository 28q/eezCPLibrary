---
title: 隣接交換と0→1の回数制約付きの K 個の1の取得最小費用
documentation_of: ../../daily/algorithm/NearbyPickupOrFabrication.hpp
---

二値列の中心位置を一つ選ぶ。隣接交換または中心以外の0→1置換を許し、中心の1を取得する。置換回数の上限付きで計 K 個の1を取得する最少回数を求める。

## API

`eez::daily::nearby_pickup_or_fabrication(a,k,changes)`

moves、中心 center、既存から取る個数 originals。達成不可は nullopt。 初期中心の1は無料で回収。0個要求は0手。長さ1以下では新規配置で回収できない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NearbyPickupOrFabrication.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(nearby_pickup_or_fabrication({0,0,0},2,2)->moves==4);
}
~~~

## 成立する理由

既存の1を取る費用は距離、新設を隣から入れる費用は2。新設回数の制約から必要な個数と、距離が2未満の既存個数の大きい方を採る。中心固定の最近傍の費用和は個数・座標和の累積値から求まる。

**関連問題：** [LC3086](https://leetcode.com/problems/minimum-moves-to-pick-k-ones/)
