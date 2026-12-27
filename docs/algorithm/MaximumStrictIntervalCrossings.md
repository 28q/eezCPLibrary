---
title: 真に交差する既知区間が最多となる一区間を選ぶ
documentation_of: ../../daily/algorithm/MaximumStrictIntervalCrossings.hpp
---

整数範囲 $[0,B]$ の内側で一区間 $[l,r]$ を選ぶ。既知区間と端点の順番が厳密な交互になる個数を最大化し、同率なら $(l,r)$ の辞書順最小を求める。

## API

`eez::daily::maximum_strict_interval_crossings(bound,segments)`

最大個数と両端。端点の一致・包含・離れている場合はいずれも交差とみなさない。 境界 $B\ge1$、既知区間の両端も $0\le L<R\le B$。

**計算量：** 座標圧縮を含め $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumStrictIntervalCrossings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=maximum_strict_interval_crossings(6,{ {1,3},{2,4} }); assert(q.count==1 && q.l==0 && q.r==2);
}
~~~

## 成立する理由

入力の $[L,R]$ が寄与する選択 $(l,r)$ の領域は $l<L<r<R$ と $L<l<R<r$ の直積二つ。左端を掃きながら右端の寄与を区間加算する。比較は端点またはその直後でしか変わらず、交差数 0 しかない場合は $(0,1)$ が最小である。

**関連問題：** [ABC360F](https://atcoder.jp/contests/abc360/tasks/abc360_f)
