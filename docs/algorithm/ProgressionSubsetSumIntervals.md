---
title: 等差数列の部分集合和を剰余ごとの区間に分解する
documentation_of: ../../daily/algorithm/ProgressionSubsetSumIntervals.hpp
---

初項 $A$、公差 $D$、長さ $N$ の等差数列から部分集合を選ぶ。可能な和の全体を圧縮して表し、異なる和の数を求める。

## API

`eez::daily::progression_subset_sum_intervals(n,first,delta)`

distinct は個数、quotients[r] は閉区間 [l,h] の列。各整数和は r+step×q（q が区間内）。 空部分集合も含む。$0\le N\le10^6$。符号反転を自由に選んだ全体和の種類数も distinct に等しい。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ProgressionSubsetSumIntervals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=progression_subset_sum_intervals(3,1,1); assert(q.distinct==7 && q.quotients.at(0).front().second==6);
}
~~~

## 成立する理由

k 個選ぶと添字和は先頭 k 個と末尾 k 個の和の間の整数をすべて取る。選択位置を1ずつ右へずらして両端をつなげるためである。各 k で和の剰余が固定されるため、同じ剰余の商区間を併合する。

**関連問題：** [ABC147F](https://atcoder.jp/contests/abc147/tasks/abc147_f)
