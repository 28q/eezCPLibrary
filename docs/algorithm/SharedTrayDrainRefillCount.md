---
title: 全皿の一斉回収と均等補充で到達する配列を数える
documentation_of: ../../daily/algorithm/SharedTrayDrainRefillCount.hpp
---

非負整数列の全正要素から1ずつ袋に回収するか、袋から全要素へ1ずつ配る操作を行う。空の袋から始めて到達できる配列の種類数を求める。

## API

`eez::daily::shared_tray_drain_refill_count(piles)`

袋が不足する補充は不可。並べた皿の状態数を符号なし64ビットで正確に返す。 非負の int。空配列の状態は1種類。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(N+2))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SharedTrayDrainRefillCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(shared_tray_drain_refill_count({1,1})==2);
}
~~~

## 成立する理由

すべての状態は各成分の正部分 max(0,a_i−x) に共通量 y を足したもの。x が初期最少値以上なら最大値と最小値の差から x が一意。回収済み数を N で割った床以下の各 y は実現可能で、その数を高さの間でまとめて床和する。

**関連問題：** [ABC313G](https://atcoder.jp/contests/abc313/tasks/abc313_g)
