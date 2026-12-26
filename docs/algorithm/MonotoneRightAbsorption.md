---
title: 右が左以上の隣接対を足し合わせて最大の一要素を作る
documentation_of: ../../daily/algorithm/MonotoneRightAbsorption.hpp
---

非負の隣接対 $(x,y)$ で $x\le y$ なら、二つを一個の $x+y$ に置き換えられる。作れる単一要素の最大値を求める。

## API

`eez::daily::monotone_right_absorption(a)`

最大値 `value` と、それを作る半開区間 `left,right`。 返った区間を右端から左へ順に結合すればよい。空列では空区間・値0。負値は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MonotoneRightAbsorption.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=monotone_right_absorption({2,3,7,9,3});
    assert(x.value==21 && x.left==0 && x.right==4);
}
~~~

## 成立する理由

区間の先頭から右を一つにまとめられる最大質量を右から求める。左の値がその質量より大きければ、左を他と先に結合しても小さくならず境界は越えられない。そうでなければ全質量を結合する方が、その先さらに左を吸収できる条件でも不利にならない。

**関連問題：** [LC2789](https://leetcode.com/problems/largest-element-in-an-array-after-merge-operations/)
