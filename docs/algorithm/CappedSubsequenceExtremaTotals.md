---
title: 個数上限付き部分列の最小値・最大値を別々に合計する
documentation_of: ../../daily/algorithm/CappedSubsequenceExtremaTotals.hpp
---

整数列の非空部分列で長さ $K$ 以下のもの全てに対し、最小値の総和と最大値の総和を求める。

## API

`eez::daily::capped_subsequence_extrema_totals(a,k)`

minimum と maximum を法 1000000007 で返す。同じ値でも異なる添字なら別。 $0\le K,\;N<1000000007$。空なら双方0。

**計算量：** 固定法で $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CappedSubsequenceExtremaTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=capped_subsequence_extrema_totals({1,2,3},2); assert(q.minimum==10 && q.maximum==14);
}
~~~

## 成立する理由

値順に並べると順位 i の項を最大とする選択数は、前の i 項から K−1 個以下を選ぶ数。この部分二項和は前順位の2倍からはみ出した1項を引けば更新できる。最小側は順位を逆にする。

**関連問題：** [LC3428](https://leetcode.com/problems/maximum-and-minimum-sums-of-at-most-size-k-subsequences/)
