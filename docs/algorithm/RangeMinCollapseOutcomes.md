---
title: 区間を最小値1項に縮約して得られる相異なる列の個数
documentation_of: ../../daily/algorithm/RangeMinCollapseOutcomes.hpp
---

相異なる整数列の連続区間を、その最小値一個に置き換えられる。何回でも行って得られる相異なる列の個数を所定の法で求める。

## API

`eez::daily::range_min_collapse_outcomes(a,mod)`

零回の操作も含む結果の個数。空の入力なら空列の一通り。 元要素の重複は無効。法は正の int で素数とは限らない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間（値の相異チェック込み）、$O(N)$ 空間。計数自体は $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RangeMinCollapseOutcomes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(range_min_collapse_outcomes({2,1,3},17)==4);
}
~~~

## 成立する理由

隣り合って残る二点間に両端より小さい値があれば、その値を消すことはできない。それ以外の隙間は小さい端から吸収できる。左の最終生存点別の通り数を単調スタックと累積和で集計し、右端まで吸収できる状態だけを足す。

**関連問題：** [CF1913D](https://codeforces.com/contest/1913/problem/D)
