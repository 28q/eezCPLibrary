---
title: 点倍増で非減少列にする最少指数列を出力する
documentation_of: ../../daily/algorithm/OrderedDoublingExponents.hpp
---

正整数列の一つの値を選び二倍にできる。全体を非減少にする最少操作回数と各点で二倍にする回数を求める。

## API

`eez::daily::ordered_doubling_exponents(a)`

最少総数と、実際の巨大整数を作らずに表す各位置の指数。 入力は正の int。最少総数が int64_t を超えたら overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間（固定幅整数）。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedDoublingExponents.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ordered_doubling_exponents({8,3,2}); assert(p.operations==5);
}
~~~

## 成立する理由

先頭から前の値以上になる最小指数を選べば、後続の制限も最も弱い。隣接する元の値のビット長の差から必要な指数差を二候補に絞り、整数比較で正確に切り上げる。

**関連問題：** [CF1883E](https://codeforces.com/contest/1883/problem/E)
