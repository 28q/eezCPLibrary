---
title: 2機械フローショップの最短完了時刻
documentation_of: ../../daily/optimization/TwoMachineFlowShop.hpp
---

各仕事が機械 $1$、機械 $2$ の順に処理される。全仕事を終える時刻が最小となる実施順を求める。

## API

- `two_machine_flow_shop(jobs)`：各仕事を `FlowShopJob{first, second}` で指定する。
- `makespan` は全仕事の完了時刻、`order` は元の0始まりの仕事番号の実施順（両機械で同じ順）。`first_finish[i]`、`second_finish[i]` は元の仕事 $i$ の各機械での完了時刻。

## 使用例

第1工程が短い仕事1を先に置くと、両工程が時刻6で完了する。完了時刻配列は元の入力順。

~~~cpp
#include "daily/optimization/TwoMachineFlowShop.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const FlowShopJob jobs[]{ {4,1}, {1,4}};
    const auto r = two_machine_flow_shop(jobs);
    assert(r.makespan == 6 && r.order[0] == 1);
    assert(r.second_finish[0] == 6 && r.second_finish[1] == 5);
}
~~~

## 制約（適用条件）

- 各機械は同時に一つだけ処理できる。同じ仕事の二つの工程は重ねない。開始時刻の制約と工程の中断はない。
- 処理時間は符号なし64ビット（$0$ 可）。最小完了時刻が `uint64_t` で表せなければ `std::overflow_error`。仕事が0件なら完了時刻は0で、順序と完了時刻配列は空。
- Johnson則により、第1工程が第2工程以下の仕事を前半に、第1工程が長い仕事を後半に置く。前半は第1工程の昇順、後半は第2工程の降順。
  $N$ を仕事数として、時間 $O(N\log N)$（$N\ge2$、$N\le1$ は定数時間）、空間 $O(N)$。
