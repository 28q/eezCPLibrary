---
title: 一定長ごとの切上げ課金を引いた最適連続区間を求める
documentation_of: ../../daily/algorithm/RoundedBlockPenaltySubarray.hpp
---

整数列の両端を削って連続区間を残す。長さ $s$ のとき課金は $K\lceil s/M\rceil$。元の区間和から課金を引いた値を最大化する。

## API

`eez::daily::rounded_block_penalty_subarray(a,m,k)`

最大得点と0始まり半開区間。空区間は得点零。 $M>0$、$K\ge0$ は int。$M$ が列長を超えても値域に比例しては確保しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $D=\min(M,N+1)$ として $O(N\log D)$ 時間、$O(D)$ 空間（$D=1$ は線形）。

## 使用例

~~~cpp
#include "daily/algorithm/RoundedBlockPenaltySubarray.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=rounded_block_penalty_subarray({2,-4,15,-3,4,8,3},3,10); assert(p.score==7);
}
~~~

## 成立する理由

切れ目 $i$ には補正累積和 $S_i-K\lfloor i/M\rfloor$ を使う。左端の余りが右端の余りより小さい場合だけ追加課金一回。左右の余り範囲それぞれから最小補正値とその添字を引く。

**関連問題：** [CF1197D](https://codeforces.com/contest/1197/problem/D)
