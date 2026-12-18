---
title: Wythoff ゲームの勝敗と必勝手
documentation_of: ../../daily/math/WythoffGame.hpp
---

## 問題

二つの石の山が与えられる。一方の山から任意個、または両方から同じ正の個数を取るゲームで、負け局面か判定し必勝手を求める。

## API

`wythoff_winning_move(a,b)`

最後に手が出せない側が負ける通常ルール。山は非負で、負け局面なら `nullopt`。
勝ち局面なら勝つための操作後の山を入力と同じ順番で返す。
型は厳密な符号付き整数。乗算や二分探索の中間計算が収まる幅を選ぶ。浮動小数点で黄金比を丸めない。

## 計算量

時間 \(O(\log(a+b+2))\) 回の整数演算、追加領域は定数個の整数。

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
