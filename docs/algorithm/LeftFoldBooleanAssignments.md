---
title: 左から AND・OR を畳み込んだ真偽値の代入数を求める
documentation_of: ../../daily/algorithm/LeftFoldBooleanAssignments.hpp
---

独立な真偽変数を、指定された AND / OR の順で左から結合する。結果が真または偽になる代入数をそれぞれ求める。

## API

`eez::daily::left_fold_boolean_assignments(ops)`

{偽,真} の正確な代入数を 64 bit で返す。 演算子は列挙値 BooleanFoldOp::And / Or。演算子が 62 個以下なら両端を含む全ケースが表現可能。空の演算子列には変数が一つある。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/LeftFoldBooleanAssignments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using B=BooleanFoldOp; auto q=left_fold_boolean_assignments({B::And,B::Or}); assert(q[0]==3 && q[1]==5);
}
~~~

## 成立する理由

左までの真偽状態に対し、次の変数の 0 と 1 をそれぞれ割り振る。AND は右が 1 のときだけ真を引き継ぎ、OR は右が 0 のときだけ偽を引き継ぐ。

**関連問題：** [ABC189D](https://atcoder.jp/contests/abc189/tasks/abc189_d)
