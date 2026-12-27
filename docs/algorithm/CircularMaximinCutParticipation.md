---
title: 円環の分割片の最小重みを最大にし、使える切れ目を求める
documentation_of: ../../daily/algorithm/CircularMaximinCutParticipation.hpp
---

非負重みの円環を $K$ 個の非空な連続片に分ける。各片の重みの最小を最大化し、最適な分け方のどれかで使える切れ目をすべて求める。

## API

`eez::daily::circular_maximin_cut_participation(a,k)`

minimum は最適値、can_start[i] は要素 i の直前を最適解の境界にできるか。 $2\le K\le N$。一周を必ず全配分。長さは $\mathrm{INT\_MAX}/4$ 以下。

**計算量：** $O(N\log K\,(1+\log(1+W/K)))$ 時間、$O(N)$ 空間。$W$ は重み総和。

## 使用例

~~~cpp
#include "daily/algorithm/CircularMaximinCutParticipation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=circular_maximin_cut_participation({2,2,2,2},2); assert(q.minimum==4 && q.can_start[3]);
}
~~~

## 成立する理由

下限を固定して各始点から最短の合法片を取る。二周列上でその遷移をちょうど $K$ 回適用し一周内なら、余りは最後の片へ含められる。遷移の二乗と二分探索を使い、最適値でもう一度全始点を判定する。

**関連問題：** [ABC370F](https://atcoder.jp/contests/abc370/tasks/abc370_f)
