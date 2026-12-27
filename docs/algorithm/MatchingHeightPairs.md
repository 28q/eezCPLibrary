---
title: 上下の高さを削って合計をそろえ、上列の傾きも抑える
documentation_of: ../../daily/algorithm/MatchingHeightPairs.hpp
---

上下二列の非負の高さが与えられ、任意の高さを 1 ずつ削れる。各対の和を同じ $H$ にして、上列の隣接差を $X$ 以下にする最少削減量を求める。

## API

`eez::daily::matching_height_pairs(upper,lower,x)`

最少削減量、共通和、実現する上下二列を返す。 同じ長さの非負 int 列と $X\ge0$ を渡す。空列は共通和・削減量とも 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MatchingHeightPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=matching_height_pairs({8,1},{1,8},1); assert(q.height==3 && q.removed==12);
}
~~~

## 成立する理由

上列の座標ごとに取り得る最大の高さ $U'_i$ は、元の高さから傾き制約を左右に伝播して決まる。共通和は全位置で $U'_i+D_i$ 以下。これらの最小値を $H$ とし、上列を $\min(H,U'_i)$ とすると下列も上限内で傾き制約が保たれる。

**関連問題：** [ABC395F](https://atcoder.jp/contests/abc395/tasks/abc395_f)
