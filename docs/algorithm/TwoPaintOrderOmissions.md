---
title: 指定区間をちょうど2個削除したときの最大被覆点数
documentation_of: ../../daily/algorithm/TwoPaintOrderOmissions.hpp
---

点列に塗る区間が複数与えられる。ちょうど二つの指示を取り消し、残る指示が一回以上塗る点の総数を最大化する。

## API

`eez::daily::two_paint_order_omissions(n,intervals)`

被覆点数と取り消す二つの0始まり指示番号。 指示は非空半開区間で、少なくとも二つ必要。重複区間を別指示として受け付ける。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M^2)$ 時間、$O(N)$ 補助空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoPaintOrderOmissions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_paint_order_omissions(5,{ {0,2},{1,4},{3,5} }); assert(p.covered==3);
}
~~~

## 成立する理由

一重被覆点は、それぞれの取り消す区間に入れば失われる。二重被覆点は、両方の共通部分にあるときだけ失われる。それ以外は残るので、被覆深さ別の累積和から各組の損失を定数時間で評価する。

**関連問題：** [CF1132C](https://codeforces.com/contest/1132/problem/C)
