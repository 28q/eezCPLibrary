---
title: 締切前に最終ジョブを開始する選択の最大価値
documentation_of: ../../daily/algorithm/ClosingTimeLastJobChoice.hpp
---

一人で処理する仕事列から好きな順に仕事を選ぶ。全仕事は締切より前に開始する必要があるが、最後の仕事は締切以後に終了してもよい。得られる合計価値の最大値を求める。

## API

`eez::daily::closing_time_last_job_value(jobs,time_limit)`

選ばない選択を含む最大価値を int64_t で返す。 仕事は {所要時間,価値}。所要時間と締切は非負 int、価値は任意の int。締切 0 では一つも開始できない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NT)$ 時間、$O(T)$ 空間（正の締切 $T$）。

## 使用例

~~~cpp
#include "daily/algorithm/ClosingTimeLastJobChoice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(closing_time_last_job_value({ {2,3},{3,7},{100,10} },4)==17);
}
~~~

## 成立する理由

選んだ仕事のうち最後の一件だけを時間免除として記録する。通常時間の総和が締切未満であれば通常の全仕事を先に実行してから最後の一件を開始できる。各仕事は選ばない・通常・最後の三択。

**関連問題：** [ABC145E](https://atcoder.jp/contests/abc145/tasks/abc145_e)
