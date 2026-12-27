---
title: 異なるサイコロで交互に進む二人の先着勝率
documentation_of: ../../daily/algorithm/AlternatingDiceFinishRace.hpp
---

二人が別々の開始位置から、交互に各自の一様サイコロを振って前進する。先にゴールに到達または通過した方が勝つ場合の先手勝率を求める。

## API

`eez::daily::alternating_dice_finish_race(goal,a,b,p,q)`

先手が同じ投数で先に動くことを含めた確率を $998244353$ で返す。 初期位置は 0 以上ゴール未満、各サイコロは 1 から面数（法より小さい）まで。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 残り距離 $D_A,D_B$ として $O(D_A^2+D_B^2+\log p_0)$ 時間、$O(D_A+D_B)$ 空間（法 $p_0=998244353$）。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingDiceFinishRace.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(alternating_dice_finish_race(4,0,0,1,1)==1);
}
~~~

## 成立する理由

各人の初到達投数分布は独立。未到達位置の確率をスライド和で一投更新すると、全生存確率の減少分がその投数での到達確率。先手の各投数に対し、後手がその直前までに終わっていない確率を掛ける。

**関連問題：** [ABC298E](https://atcoder.jp/contests/abc298/tasks/abc298_e)
