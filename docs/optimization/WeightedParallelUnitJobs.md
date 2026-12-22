---
title: 並列機械で締切内に終える単位長ジョブの最大総重み
documentation_of: ../../daily/optimization/WeightedParallelUnitJobs.hpp
---

開始可能時刻・締切・重みを持つ単位長の仕事列に対し、同じ機械を複数台使い、締切内に実施する仕事の総重みを最大化する。

## API

- `weighted_parallel_unit_jobs(jobs,machines)`：各仕事は `WeightedParallelUnitJob{release,deadline,weight}`。時刻 $t$ に開始すれば区間 $[t,t+1)$ を使用し、$release\leq t<deadline$ のとき実施可能。
- 結果の `weight` が最大値、`jobs` が元の仕事番号・機械番号・開始時刻の組 `{id,machine,start}`。仕事番号と機械番号は 0-indexed。配列は開始時刻の非減少順で、同時刻の並びは元の入力順とは限らない。重み $0$ 以下は選ばない。
- 空の実施可能区間は選ばない。機械が0台なら空の割当を返す。ただし逆転区間はその場合も `std::invalid_argument`。

## 使用例

1台なので、時刻0の候補からは重い仕事1を選ぶ。時刻1に仕事2を置くと総重み15。

~~~cpp
#include "daily/optimization/WeightedParallelUnitJobs.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const WeightedParallelUnitJob jobs[]{ {0,1,2}, {0,1,8}, {1,2,7}, {1,2,0}};
    const auto r = weighted_parallel_unit_jobs(jobs, 1);
    assert(r.weight == 15 && r.jobs.size() == 2);
    assert(r.jobs[0].id == 1 && r.jobs[1].id == 2);
}
~~~

## 制約（適用条件）

- 時刻・重みは符号付き64ビットで、負も可。仕事数は $2^{31}-1$ 以下。最適な総重みが符号なし64ビットを超える場合は `std::overflow_error`。
- 時刻を端点で区切り、区間ごとの容量への増加路を使う。最悪時間は $O(N^3)$、空間は $O(N)$。巨大な時刻範囲を展開しない。

検索例：締切内に終える仕事の価値を最大化、重み付き単位長並列スケジュール、weighted parallel unit job scheduling.
