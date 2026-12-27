---
title: 時間とともに増える仕事の処理時最大値を抑える
documentation_of: ../../daily/algorithm/RisingLoadDeadlineSchedule.hpp
---

各仕事の初期負荷と一刻当たりの増分が与えられる。時刻 0 から一刻につき一つを処理し、処理時の負荷の最大値を最小にする順番を求める。

## API

`eez::daily::rising_load_deadline_schedule(items)`

最小の最大負荷と、それを達成する仕事添字の順列を返す。 {初期負荷,増分} はいずれも非負 int。増分 0 に対応する。空列では最大負荷を 0 とする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(H+2)+N\log N)$ 時間、$O(N)$ 空間。$H$ は全件を最終時刻まで待たせた負荷の最大値。

## 使用例

~~~cpp
#include "daily/algorithm/RisingLoadDeadlineSchedule.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=rising_load_deadline_schedule({ {10,1},{2,15} }); assert(q.peak==11 && q.order[0]==1);
}
~~~

## 成立する理由

負荷上限を固定すると各仕事の最終可能時刻が定まる。どの時刻までにも、その時刻を締切とする仕事の累計が使用できる時刻数を超えないことが必要十分。上限を二分探索して最後に締切順を復元する。

**関連問題：** [ABC023D](https://atcoder.jp/contests/abc023/tasks/abc023_d)
