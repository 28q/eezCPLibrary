---
title: 重み付き完了時刻の総和を最小にする順序
documentation_of: ../../daily/optimization/WeightedCompletionSchedule.hpp
---

各仕事の処理時間と重みが与えられる。全仕事を1台で処理するとき、完了時刻に重みを掛けた値の総和を最小にする。

## API

- `weighted_completion_schedule(jobs)`：各仕事は `WeightedCompletionJob{duration,weight}`。
- `cost` は最小値、`order` は実施順の元の0始まりの仕事番号、`completion[i]` は元の仕事 $i$ の完了時刻。
- 時刻 $0$ から全仕事が開始可能。仕事の中断なし。処理時間・重みは非負。

## 使用例

両方が時刻0に開始可能なら、短く重い仕事1を先に置く。重み付き完了時刻の和は16。

~~~cpp
#include "daily/optimization/WeightedCompletionSchedule.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const WeightedCompletionJob jobs[]{ {5,1}, {1,10}};
    const auto r = weighted_completion_schedule(jobs);
    assert(r.cost == 16 && r.order[0] == 1);
    assert(r.completion[1] == 1 && r.completion[0] == 6);
}
~~~

## 制約（適用条件）

- 処理時間と重みは `int64_t` で、負なら `std::invalid_argument`。
  完了時刻や最小目的値が `uint64_t` を超える場合は `std::overflow_error`。重みがすべて0でも、完了時刻の範囲検査は行う。
- 正の重みの仕事を処理時間÷重みの昇順に並べ、重み0の仕事は後ろに置く。同率の仕事は元の入力順。
  比を整数演算だけで比較する。仕事数と処理時間・重みの最大値をそれぞれ $N,C$ とする。$N\ge2$、$C\ge2$ で時間 $O(N\log N\log C)$、領域 $O(N)$。$N\le1$ ならいずれも定数、$C\le1$ なら 1 回の比較が定数時間。

検索例：重み付き平均完了時刻の最小化、Smith則、weighted sum of completion times.
