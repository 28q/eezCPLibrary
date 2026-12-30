---
title: 周期 H の累積値を指定区間に収める回数の最大化
documentation_of: ../../daily/algorithm/RoundedSleepSchedule.hpp
---

増分列 a に対し、各項で a[i] または a[i]−1 を選んで累積値を法 H で計算する。各累積値が指定の閉区間に入る回数を最大化する。

## API

`eez::daily::rounded_sleep_schedule(durations,h,low,high)`

時間帯内に着く最大日数。 開始は時刻0。各日数は正。指定時間帯は一周期内の連続閉区間。範囲不正は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $N>0$ で $O(NH)$ 時間（空列の初期化は $O(H)$）・$O(H)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RoundedSleepSchedule.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(rounded_sleep_schedule({2,2},4,2,2)==1);
}
~~~

## 成立する理由

その日の朝の時計の値が同じなら以後の選択肢は同じ。これまでの最多日数だけを残し、通常どおり進む場合と1単位短縮する場合へ遷移する。同日の遷移を再利用しないように配列を交互に使う。

**関連問題：** [CF1324E](https://codeforces.com/problemset/problem/1324/E)
