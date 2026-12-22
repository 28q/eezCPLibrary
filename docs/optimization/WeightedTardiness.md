---
title: 重み付き遅れ時間の最小化
documentation_of: ../../daily/optimization/WeightedTardiness.hpp
---

各仕事の処理時間、締切、重みが与えられる。1台で全仕事を処理するとき、締切を超えた時間と重みの積の総和を最小にする。

## API

- `weighted_tardiness(jobs)`：各仕事は `TardinessJob{duration,due,weight}`。結果の `cost` が最小費用、`order` が元の 0-indexed 仕事番号の実施順。入力が空なら費用 $0$ と空の実施順を返す。
- 時刻 $0$ から順番に、休止・中断なしで処理する。完了時刻を $C_i$ とすると、仕事の費用は $w_i\max(0,C_i-d_i)$。

## 使用例

締切1の仕事1を先に処理する。その後に仕事0を完了すると、1だけ遅れて費用は2。

~~~cpp
#include "daily/optimization/WeightedTardiness.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const TardinessJob jobs[]{ {3,3,2}, {1,1,5}};
    const auto r = weighted_tardiness(jobs);
    assert(r.cost == 2 && r.order[0] == 1 && r.order[1] == 0);
}
~~~

## 制約（適用条件）

- 仕事数は $N\leq20$。値、全処理時間、最適費用は符号なし64ビット。上限を超える候補は除外する。全処理時間または真の最小費用が範囲外なら `std::overflow_error`、$N>20$ は `std::length_error`。処理時間 $0$、重み $0$、値 `UINT64_MAX` は有効。
- 時間 $O(N2^N)$、追加領域 $O(2^N)$。各集合の最後に処理する仕事を選ぶ部分集合 DP。
