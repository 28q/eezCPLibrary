---
title: 区間加算後に増加列と減少列へ分けるときの最小ピークを得る
documentation_of: ../../daily/algorithm/RangeAddMonotoneSplitPeak.hpp
---

整数列 $A_i=B_i+C_i$ で $B$ を非減少、$C$ を非増加にする。区間加算のたびに、両列全体の最大値をどこまで下げられるか求める。

## API

`eez::daily::RangeAddMonotoneSplitPeak(a); add(l,r,x); minimum_peak()`

現在の最適最大値。元列や二つの分解列を毎回再計算しない。 初期列は非空の int。半開区間に int を加える。保持する差・正差和・先頭値との合計の int64_t 範囲を超える更新は適用せず overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、更新・取得 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/RangeAddMonotoneSplitPeak.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RangeAddMonotoneSplitPeak p({1,3,2}); assert(p.minimum_peak()==2); p.add(1,3,2); assert(p.minimum_peak()==3);
}
~~~

## 成立する理由

正の隣接差は必ず $B$ が吸収する。正の差のみを $B$ に割り当てると $B_{N-1}+C_0=A_0+\sum\max(0,A_i-A_{i-1})$ が最小。初期値の振り分けを変えて両端を均衡させれば、その半分の天井を達成する。区間加算は境界二差だけに作用する。

**関連問題：** [CF1406D](https://codeforces.com/contest/1406/problem/D)
