---
title: 円環で選んだ要素と両隣を削除する選択値総和の最大化
documentation_of: ../../daily/algorithm/CircularTripleSliceDraft.hpp
---

3M 個の整数を円環上に並べる。一点を選んでその値を得点に加え、その時点で残存する両隣とともに3点を削除する。M 回で得られる得点和を最大化する。

## API

`eez::daily::circular_triple_slice_draft(a)`

最大得点。負値を含んでも全ラウンドを行う。 長さは 3 の倍数。不一致は `invalid_argument`。長さ 0 の得点は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、補助領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/CircularTripleSliceDraft.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(circular_triple_slice_draft({1,2,3,4,5,6})==10);
}
~~~

## 成立する理由

採用点は元の円環で隣接できない。逆に $M$ 個の非隣接な採用点を固定すると、非採用点が $2M$ 個なので採用点間の隙間が 2 以上の箇所がある。そこに隣接する採用点を選べば、両側の空きを一個ずつ消しても、その両隣にいた別の採用点同士が隣接しない。帰納的に採用可能。よって円環の正確に $M$ 個の非隣接点の最大重みを、先頭または末尾を除いた二つの区間で解けばよい。

**関連問題：** [LC1388](https://leetcode.com/problems/pizza-with-3n-slices/)
