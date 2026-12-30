---
title: 周期的な接頭辞加算か固定点数の加算と全代入0を選ぶ最大得点
documentation_of: ../../daily/algorithm/PeriodicPrefixHarvest.hpp
---

$D$ 日間、毎日その日の指定接頭辞に一を足すか、$a_i=i+1$ の個数を得点に加えて全列を零に戻す。接頭辞長の列は周期的に繰り返す。得点の最大値を求める。

## API

`eez::daily::periodic_prefix_harvest(a,widths,days)`

最大得点と最初に全消去する日（1始まり、日数ゼロなら0）。 非空列・非空周期、接頭辞長は $1\ldots N$。日数は非負の `int64_t`。最初の収穫後は加算と収穫を交互に行えばよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(K+N\min(D,N))$ 時間、$O(N)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicPrefixHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=periodic_prefix_harvest({1,2,3},{1,3,2,3},6); assert(p.score==5 && p.first_day==1);
}
~~~

## 成立する理由

全消去後の列は非増加なので増加列 $1,2,\ldots$ との一致は高々一つ。加算一回と収穫一回で必ず一点取れる。最初の収穫で得られるのは高々 $N$ 点なので、最初の $2N+1$ 日を越えて待つことに利はない。

**関連問題：** [CF1917C](https://codeforces.com/problemset/problem/1917/C)
