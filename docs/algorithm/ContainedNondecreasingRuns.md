---
title: 指定範囲の中の非減少区間数を定数時間で求める
documentation_of: ../../daily/algorithm/ContainedNondecreasingRuns.hpp
---

整数列を前処理し、指定した半開範囲内に完全に含まれる非空非減少連続区間の個数を求める。

## API

`eez::daily::ContainedNondecreasingRuns(a).count(l,r)`

count(l,r) は int64_t。空区間は0。範囲外は out_of_range。

**計算量：** 構築 $O(N)$ 時間・空間、照会 $O(1)$ 時間。

## 使用例

~~~cpp
#include "daily/algorithm/ContainedNondecreasingRuns.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ContainedNondecreasingRuns q({3,1,2}); assert(q.count(0,3)==4);
}
~~~

## 成立する理由

各左端からの極大非減少ランの終点と、各右端で終わるランの長さの累積和を持つ。左端のランだけ三角数で数え、それ以降のランの寄与は累積差で足す。

**関連問題：** [LC3748](https://leetcode.com/problems/count-stable-subarrays/)
