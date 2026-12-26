---
title: 倍化と切捨て半減で正整数を同じ値にする最少手数
documentation_of: ../../daily/algorithm/DoubleFloorHalveMeeting.hpp
---

各正整数を個別に二倍、または二で割って切り捨てられる。全要素を同じ正の値にする最少総手数と、その実行方法を求める。

## API

`eez::daily::double_floor_halve_meeting(a)`

共通値・最少手数・各点で先に行う半減数と後で行う倍化数。 値は正の int。空入力での共通値は便宜上一。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NB+B^2)$ 時間、結果を除いて $O(B)$ 空間。$B$ は最大値のビット長。

## 使用例

~~~cpp
#include "daily/algorithm/DoubleFloorHalveMeeting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=double_floor_halve_meeting({8,4,2}); assert(p.target==4 && p.operations==2);
}
~~~

## 成立する理由

二倍してから半減する連続二手は打ち消せる。共通の最終値は入力全部の共通ビット接頭辞に含まれる奇数接頭部と、続く零列で表せる。奇数接頭部を固定すると、各点の寄与は元の零列長との差の絶対値と定数であり、最良の零列長は中央値。

**関連問題：** [CF558C](https://codeforces.com/contest/558/problem/C)
