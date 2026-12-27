---
title: 禁止区間を丸ごと含まない区間数と一件解除の効果
documentation_of: ../../daily/algorithm/ForbiddenIntervalContainmentCounts.hpp
---

位置列と禁止区間列から、いずれの禁止区間も完全には含まない非空連続区間の数を求める。さらに各禁止区間だけを一つ解除したときに何個増えるかを求める。

## API

`eez::daily::forbidden_interval_containment_counts(n,forbidden)`

元の区間数、一件解除後に得られる最大数、各禁止区間の解除で増える区間数。 禁止区間は 0 始まり非空半開。重複した禁止も別項目として保持し、片方だけ除いても同じ禁止は残る。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M)$ 時間・空間（$M$ 個の禁止）。

## 使用例

~~~cpp
#include "daily/algorithm/ForbiddenIntervalContainmentCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=forbidden_interval_containment_counts(3,{ {0,2},{1,3} }); assert(p.base==3 && p.best==4);
}
~~~

## 成立する理由

左端を右から走査し、開始点が現在位置以上の全禁止の右端から最小・二番目を保つ。選べる右端は最小の禁止終了点の直前まで。最小の一項を除いたときだけ、二番目まで延ばせる。

**関連問題：** [ABC377D](https://atcoder.jp/contests/abc377/tasks/abc377_d)
