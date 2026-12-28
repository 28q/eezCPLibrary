---
title: 一項を変更して得られる最長非減少区間を復元する
documentation_of: ../../daily/algorithm/OneReplacementNondecreasingRun.hpp
---

整数列の高々一項を任意の整数に取り替え、非減少となる最長の連続区間を求める。

## API

`eez::daily::one_replacement_nondecreasing_run(a)`

半開区間 left,end と変更する index,value。変更不要は index=−1。空列は空区間。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneReplacementNondecreasingRun.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=one_replacement_nondecreasing_run({1,2,3,1,2}); assert(p.end-p.left==4);
}
~~~

## 成立する理由

各位置で終わる・始まる非減少ランを求める。変更点の片側だけへ伸ばす場合と、両隣が大小条件を満たしてランを連結できる場合を比べる。

**関連問題：** [LC3738](https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/)
