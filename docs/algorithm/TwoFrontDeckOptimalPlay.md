---
title: 二山の先頭を交互に取るゲームの得点と手順を求める
documentation_of: ../../daily/algorithm/TwoFrontDeckOptimalPlay.hpp
---

整数が上から順に並ぶ二つの山がある。二人が交互に好きな山の先頭を一枚取りその値を得る。すべて取るまで両者が最善を尽くしたときの得点と手順を求める。

## API

`eez::daily::two_front_deck_optimal_play(a,b)`

first, second が先手・後手の得点。decks は 0（左）／1（右）の選択列。 負の点数・空の山にも対応。同価値の手なら左を優先。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+1)(M+1))$ 時間・空間。得点は一行分のみ、手の復元用に各状態 1 ビット。

## 使用例

~~~cpp
#include "daily/algorithm/TwoFrontDeckOptimalPlay.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=two_front_deck_optimal_play({5},{2}); assert(q.first==5 && q.second==2);
}
~~~

## 成立する理由

残り両山の先頭を状態とし、手番側から見た得点差を持つ。左を取る場合は左値から交代後の得点差を引き、右を取る場合も同様。この最大と手を保存して実際の取り順を復元する。

**関連問題：** [TDPC B](https://atcoder.jp/contests/tdpc/tasks/tdpc_game)
