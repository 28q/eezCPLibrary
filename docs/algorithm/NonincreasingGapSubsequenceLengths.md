---
title: 隣接する差の絶対値が非増加となる最長部分列を各終点で求める
documentation_of: ../../daily/algorithm/NonincreasingGapSubsequenceLengths.hpp
---

整数列から添字を順に選び、隣り合う採用値の差の絶対値を非増加にする。各位置を終点とする最長長を求める。

## API

`eez::daily::nonincreasing_gap_subsequence_lengths(a)`

出力 [i] は i を最後に採る最長長。全体の答えは要素の最大値。 同じ値や同じ差を続けてもよい。差は 64 ビットで計算し、ラベルの数値幅には依存しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((D^2+ND)\log(D+1))$ 時間、出力以外に $O(D^2)$ 空間（$D$ は相異数）。

## 使用例

~~~cpp
#include "daily/algorithm/NonincreasingGapSubsequenceLengths.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=nonincreasing_gap_subsequence_lengths({16,6,3}); assert(q.back()==3);
}
~~~

## 成立する理由

最後の値と最後の差で状態を分ける。次の差 $g$ 以上の既存差から最長長を得るため、終値ごとに可能な差を逆順圧縮した最大値用 Fenwick 木を使う。同じ入力位置を二度使わないよう反映を一括する。

**関連問題：** [LC3409](https://leetcode.com/problems/longest-subsequence-with-decreasing-adjacent-difference/)
