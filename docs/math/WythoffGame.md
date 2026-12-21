---
title: Wythoff ゲームの勝敗と必勝手
documentation_of: ../../daily/math/WythoffGame.hpp
---

## 問題

二つの石の山が与えられる。一方の山から任意個、または両方から同じ正の個数を取るゲームで、負け局面か判定し必勝手を求める。

## API

`wythoff_winning_move(a,b)`

最後に手が出せない側が負ける通常ルール。山は非負で、負の値は `std::invalid_argument`。手が出せない $(0,0)$ を含む負け局面では `nullopt`。
勝ち局面なら相手を負け局面に移す操作後の2つの山を、入力と同じ山の順番で返す（昇順への並べ替えはしない）。
型は厳密な符号付き整数。型の幅は呼び出し側で選ぶ。たとえば差を $k$ とする黄金比比較では $k^2$ や $x(x-k)$ を計算するため、山の値だけが収まっても十分ではない。固定幅でのオーバーフローは検査しない。浮動小数点で黄金比を丸めない。

## 計算量

大きい方の山の石数を $U$ とする。$U\ge2$ では $O(\log U)$ 回の整数演算と定数個の整数領域。石が各山に1個以下なら定数回。

## 使用例

~~~cpp
#include "daily/math/WythoffGame.hpp"
#include <cassert>
#include <vector>
int main() {
    assert(!eez::daily::wythoff_winning_move(3LL,5LL));
    const auto move=eez::daily::wythoff_winning_move(6LL,4LL).value();
    assert(move==std::make_pair(5LL,3LL));
}
~~~
