---
title: 各点が指定数の倍数になるまで接頭辞を加算する
documentation_of: ../../daily/algorithm/PrefixDivisibilitySteps.hpp
---

接頭辞を選び、含まれる全要素に 1 加える。各位置の値がそれぞれに指定された正整数で割り切れるようにする最少回数を求める。

## API

`eez::daily::prefix_divisibility_steps(a, divisors)`

最小総手数と、各接頭辞に加える回数。 負の初期値も可。長さ不一致や正でない除数は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixDivisibilitySteps.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=prefix_divisibility_steps({3,4},{5,3}); assert(p.total==2);
}
~~~

## 成立する理由

右から見ると、その位置を今後動かせる接頭辞の回数は、右隣までに必要だった累計回数以上となる。その下限以上で指定剰余に合う最小の累計を採る。この丸め上げは下限に関して単調なので、より大きな累計を選んでも左側の最終必要回数を改善できない。

**関連問題：** [AGC009A](https://atcoder.jp/contests/agc009/tasks/agc009_a)
