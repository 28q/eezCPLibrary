---
title: 長大な列に散在する禁止区間を避けて歩幅範囲内で進む
documentation_of: ../../daily/algorithm/SparseBlockedStrideWalk.hpp
---

$N$ マスの直線に禁止区間がある。常に $A$ 以上 $B$ 以下の整数だけ右へ進むとき、禁止マスに降りずに 0 から $N-1$ に到達できるか判定する。

## API

`eez::daily::sparse_blocked_stride_walk(n,a,b,blocked)`

列全体を展開せず、禁止区間の端と長い空白を処理して可否を返す。 $N>0,1\le A\le B\le32$。禁止区間は 0 始まり半開で、重複・空・未整列も可。

**計算量：** $K$ 区間に対し $O(K\log K+(B^2+KB)\log N)$ 時間、$O(K+B\log N)$ 空間（$B$ ビットは機械語）。

## 使用例

~~~cpp
#include "daily/algorithm/SparseBlockedStrideWalk.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(sparse_blocked_stride_walk(6,2,3,{ {1,2},{4,5} }));
}
~~~

## 成立する理由

直近 $B$ マスの到達状態をビット集合で持つ。安全なマス一歩の遷移は各ビットの行先集合の和集合なので合成でき、連続安全区間を二進累乗で飛ばせる。禁止区間では新しい到達点が生じないため情報をシフトするだけでよい。

**関連問題：** [ABC388F](https://atcoder.jp/contests/abc388/tasks/abc388_f)
