---
title: 区間の各整数を桁和で置換し、任意の位置を読む
documentation_of: ../../daily/algorithm/RangeDigitSumRewrites.hpp
---

非負整数列の指定半開区間を各値の十進桁和で一回置換する。この更新と一点参照をオンラインで処理する。

## API

`eez::daily::RangeDigitSumRewrites(a); apply(l,r); at(i)`

元列を保持するオブジェクト。区間更新で実際に変化した点数も返す。 0 始まり。値が負なら `invalid_argument`、範囲外・逆向きの添字は `out_of_range`。値は 32-bit 非負 int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、一点参照 $O(1)$。$Q$ 回の区間更新の合計は $O((N+Q)\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RangeDigitSumRewrites.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RangeDigitSumRewrites s({99,7,128}); assert(s.apply(0,3)==2 && s.at(2)==11); assert(s.apply(0,1)==1 && s.at(0)==9);
}
~~~

## 成立する理由

一桁なら次回以降も変化しないので候補集合には二桁以上の位置だけを持つ。32-bit 非負整数の桁和は 90 以下で、その後は高々 18、さらに一桁となるため、各位置の実更新は合計 3 回以下。位置の昇順走査で取りこぼしも重複もない。

**関連問題：** [CF1791F](https://codeforces.com/problemset/problem/1791/F)
