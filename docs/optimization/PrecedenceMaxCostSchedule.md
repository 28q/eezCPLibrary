---
title: 先行制約つきスケジュールの最大費用最小化
documentation_of: ../../daily/optimization/PrecedenceMaxCostSchedule.hpp
---

処理順の制約と、各仕事の完了時刻による費用が与えられる。1台で全仕事を処理するとき、各仕事の費用の最大値を最小にする。

## API

- `precedence_max_cost_schedule(duration, precedence, penalty)`：辺 `{a,b}` は $a$ を $b$ より先に処理する制約。`penalty(i,t)` は仕事 $i$ を時刻 $t$ に完了した費用。
- 結果の `order` が実施順、`completion[i]` が元の仕事 $i$ の完了時刻。`maximum_cost` は最大費用で、仕事がなければ結果は存在し、空の配列と `maximum_cost == std::nullopt` を返す。制約に閉路があれば外側の結果が `std::nullopt`。範囲外の仕事番号は `std::out_of_range`。

## 使用例

仕事0は仕事2より先にする。仕事1の完了が遅いと費用が増えるので、仕事1・0・2の順で最大費用を6にできる。

~~~cpp
#include "daily/optimization/PrecedenceMaxCostSchedule.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>

int main() {
    using namespace eez::daily;
    const std::uint64_t duration[]{2,1,3};
    const std::pair<std::size_t,std::size_t> before[]{ {0,2}};
    const auto r = precedence_max_cost_schedule(duration, before, [](auto i, auto time) {
        return (i == 1 ? 5 : 1) * static_cast<std::int64_t>(time);
    });
    assert(r && r->maximum_cost == 6 && r->order[0] == 1 && r->completion[2] == 6);
}
~~~

## 制約（適用条件）

- 処理は時刻 $0$ から中断・休止なし。処理時間 $0$ も可。全処理時間が符号なし64ビットを超えると `std::overflow_error`。費用は符号付き64ビットで、仕事ごとに完了時刻に対して単調非減少。
- 仕事数を $N$、制約数を $M$ とすると、コールバックの呼び出しは最大 $N(N+1)/2$ 回。コールバックを除く時間は $O(M+N^2)$、追加領域は $O(N+M)$。
- 後続が残っていない仕事から、その時刻での費用が最小のものを選び、末尾から確定する。
