---
title: 一項を変更して作れる最長等差区間を復元する
documentation_of: ../../daily/algorithm/SingleRepairArithmeticRun.hpp
---

整数列の高々一項を任意の整数に変更して、等差となる最長の連続区間を求める。

## API

`eez::daily::single_repair_arithmetic_run(a)`

半開 left,end、公差 delta、変更位置 index と64ビット値 value。変更なしは index=−1、空入力は空区間。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/SingleRepairArithmeticRun.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=single_repair_arithmetic_run({9,7,5,10,1}); assert(p.end-p.left==5 && p.value==3);
}
~~~

## 成立する理由

各位置から左右へ伸びる等差ランを計算する。変更点で両側をつなぐ場合、中点は両隣の平均に一意で、公差が一致するランしか延長できない。変更点が区間端に来る場合も別に試す。

**関連問題：** [LC3872](https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/)
