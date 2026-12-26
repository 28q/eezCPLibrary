---
title: 任意の部分区間を非減少にする最小単位加算数を答える
documentation_of: ../../daily/algorithm/IncreasingSubrangeEditIndex.hpp
---

固定整数列が与えられる。問い合わせごとに指定区間だけを取り出し、一点を 1 ずつ増やして非減少列にする最少手数を独立に求める。

## API

`eez::daily::IncreasingSubrangeEditIndex(a); cost(l,r)`

前計算後に半開区間 $[l,r)$ の最少手数を返す。 空区間の費用は 0。不正添字は `out_of_range`。入力列は変更しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 前計算時間・領域 $O(N\log N)$、1 問 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/IncreasingSubrangeEditIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    IncreasingSubrangeEditIndex p({7,2,5,8,3}); assert(p.cost(0,5)==12 && p.cost(1,4)==0);
}
~~~

## 成立する理由

最少加算なら各最終値は区間先頭からの接頭辞最大値となる。この値は次に厳密に大きい値が現れるまで一定。単調スタックで次の更新位置を求め、更新点のダブリング表に区間の完成列の総和を併せて記録する。最後に元の区間和を引く。

**関連問題：** [CSES 2416](https://cses.fi/problemset/task/2416/)
