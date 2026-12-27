---
title: 一度の区間反転で偶数添字の和を最大化する
documentation_of: ../../daily/algorithm/EvenPositionReversalGain.hpp
---

整数列の連続区間を高々一度だけ反転する。0 始まりの偶数添字にある要素和を最大にする区間を求める。

## API

`eez::daily::even_position_reversal_gain(a)`

最大の和と反転する半開区間。反転不要なら空区間。 任意の符号の int 値と空列に対応する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/EvenPositionReversalGain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=even_position_reversal_gain({1,8,2}); assert(q.sum==10 && q.l==0 && q.r==2);
}
~~~

## 成立する理由

奇数長の反転では各要素の添字の偶奇は変わらない。偶数長では全てが反転するので、奇数位置を正、偶数位置を負にした符号付き区間和の最大化になる。始端・終端の偶奇が同じ場合だけ比較する。

**関連問題：** [CF1373D](https://codeforces.com/contest/1373/problem/D)
