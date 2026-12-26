---
title: 等加速度の区間列から二重累積和の最高位置を計算
documentation_of: ../../daily/algorithm/CompressedAccelerationPeak.hpp
---

初速と初期位置を 0 とし、各ステップで「速度に加速度を足し、その新速度を位置に足す」。区間ごとに一定加速度と反復数が与えられたとき、1 ステップ目以降の最高位置を求める。

## API

`eez::daily::compressed_acceleration_peak(runs)`

最高位置とそれを最初に取るステップ番号。空または全て長さ 0 なら `nullopt`。 ペアは `(加速度, 反復数)`。64-bit の厳密計算のため、$|a|\le4$、非負の反復数、総反復数 $10^9$ 以下。範囲外は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 加速度区間数を $N$ として時間 $O(N)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/CompressedAccelerationPeak.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=compressed_acceleration_peak({ {-1,2},{2,3},{-3,2} }); assert(p && p->position==4);
}
~~~

## 成立する理由

各区間の $t$ ステップ後は $p+tv+a t(t+1)/2$。凸または一次なら両端、下に加速する凹区間ならさらに速度の符号が変わる時刻の前後だけを確認すればよい。同点では最も早い時刻を選ぶ。

**関連問題：** [ABC240F](https://atcoder.jp/contests/abc240/tasks/abc240_f)
