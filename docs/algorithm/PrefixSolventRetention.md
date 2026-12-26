---
title: 累積残高を負にせず最大個数の増減を採用する
documentation_of: ../../daily/algorithm/PrefixSolventRetention.hpp
---

符号付きの増減列を左から処理し、各値を採用するか飛ばす。すべての時点で残高を非負に保ちながら採用できる最大の個数を求める。

## API

`eez::daily::prefix_solvent_retention(a, initial = 0)`

最大個数を達成する位置の昇順リスト。 初期資金は非負の int。負なら `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixSolventRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(prefix_solvent_retention({4,-4,1,-3,1,-3}).size()==5);
}
~~~

## 成立する理由

各候補をいったん残し、残高が負になった時だけ、これまで残した中で最大の支出を一つ外す。新しい要素を外せば直前の状態に戻れるので一個で十分である。これは支出を処理順の期限までに収める最大件数スケジューリングに等しい。全ての非負収入は残し、支出だけを仕事とすれば各期限はその時点までの収入合計であり、超過時に最長仕事を外す交換法が適用できる。

**関連問題：** [CF1526C2](https://codeforces.com/problemset/problem/1526/C2)
