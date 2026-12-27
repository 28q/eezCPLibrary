---
title: 同値の最初と最後の距離和が最小になるように分割する
documentation_of: ../../daily/algorithm/OccurrenceSpanPartition.hpp
---

列をちょうど $K$ 個の非空連続区間に切る。各区間・各値で最初と最後の出現位置の差をとり、その総和を最小にする。

## API

`eez::daily::occurrence_span_partition(a,k)`

区間内の出現幅の最小合計。 空入力は $K=0$ のみ。それ以外は $1\le K\le N$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(KN\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OccurrenceSpanPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(occurrence_span_partition({1,2,1,2},2)==0);
}
~~~

## 成立する理由

右端を一つ延ばすと、直前の同値位置も含む区間だけに両位置の距離が加算される。全ての最後の切れ目候補をまとめて区間加算し、最小値を取ると次段の最適値になる。

**関連問題：** [CF1527E](https://codeforces.com/contest/1527/problem/E)
