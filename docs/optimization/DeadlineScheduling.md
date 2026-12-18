---
title: 締切内に実施できる仕事の最大個数
documentation_of: ../../daily/optimization/DeadlineScheduling.hpp
---

処理時間と締切を持つ仕事列に対して、1台で中断せず締切までに終えられる仕事の最大個数と、その実施順を求める。

全仕事は時刻0から開始可能。選んだ仕事を時刻0から空き時間なしで処理する。選ばなかった仕事の実施順は求めない。

## API

- `eez::daily::deadline_scheduling(jobs)`：`DeadlineJob{duration,deadline}` の `std::vector` を渡す。
- 結果の `indices` は元の0始まり添字を実施順に並べた列。最大個数は `indices.size()`、`finish` は最後に選んだ仕事の終了時刻。選択が空なら `finish=0`。
- 処理時間・締切は非負の `long long`。負なら `invalid_argument`。処理時間0と締切ちょうどの完了も扱う。

## 計算量

仕事数 $N\ge2$ で時間 $O(N\log N)$、空間 $O(N)$。$N\le1$ は定数時間・空間。
仕事を締切順に見て、締切に間に合わなくなると処理時間の長い仕事を除く。

~~~cpp
#include "daily/optimization/DeadlineScheduling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const auto chosen = deadline_scheduling({ {4, 4}, {2, 5}, {2, 5}});
    assert((chosen.indices == std::vector<std::size_t>{1, 2}));
    assert(chosen.finish == 4);
}
~~~
