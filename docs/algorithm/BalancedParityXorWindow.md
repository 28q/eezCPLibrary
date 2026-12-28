---
title: 偶奇個数差と XOR がともに指定値に等しい最長区間を求める
documentation_of: ../../daily/algorithm/BalancedParityXorWindow.hpp
---

非負32ビット列から、偶数個数と奇数個数の差が指定値、区間 XOR も指定値となる最長非空区間を求める。

## API

`eez::daily::balanced_parity_xor_window(a,target_xor=0,even_minus_odd=0)`

半開区間、該当なしは nullopt。両目標を省略すれば偶奇同数・XOR 0。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BalancedParityXorWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=balanced_parity_xor_window({3,1,3,2,0}); assert(p && p->second-p->first==4);
}
~~~

## 成立する理由

累積 XOR と偶奇差の組ごとに最初の位置を保存する。右端の状態から目標を引き戻すと、候補の最も早い左端が決まる。

**関連問題：** [LC3755](https://leetcode.com/problems/find-maximum-balanced-xor-subarray-length/)
