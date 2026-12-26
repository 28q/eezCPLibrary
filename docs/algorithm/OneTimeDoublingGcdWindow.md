---
title: 各点一度の倍化で区間の長さ×GCDを最大化する
documentation_of: ../../daily/algorithm/OneTimeDoublingGcdWindow.hpp
---

正整数列の高々 $K$ 点を一度ずつ2倍にする。連続区間の長さと最大公約数の積を最大化する。

## API

`eez::daily::one_time_doubling_gcd_window(a,k)`

最大値 `score`、半開区間 `left,right` と倍化指示 `doubled`。 `doubled` が真なら選んだ区間で2の指数が最小の全要素を2倍にする。非正の要素・負の予算は `invalid_argument`。空列はスコア0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $B$ を最大要素のビット長として、$O(NB^2)$ 時間・$O(N+B)$ 空間（GCDに $O(B)$ を見込む）。

## 使用例

~~~cpp
#include "daily/algorithm/OneTimeDoublingGcdWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=one_time_doubling_gcd_window({2,4},1);
    assert(x.score==8 && x.doubled && x.left==0 && x.right==2);
}
~~~

## 成立する理由

固定区間の奇数部分は改善せず、GCDを2倍にできる条件は2の最小指数を持つ要素が高々 $K$ 個であること。右端を固定した接尾辞の異なるGCDは約数列を作り、高々 $B$ 種類。各GCDの左端候補は連続し、最も左のものが最長。指数別に発生位置を持てば、倍化可能な左端の下限も1回の参照で得られる。

**関連問題：** [LC3574](https://leetcode.com/problems/maximize-subarray-gcd-score/)
