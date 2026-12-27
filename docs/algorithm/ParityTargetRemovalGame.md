---
title: 指定個数になるまで双方が一個ずつ除くゲームで、残り総和を奇数にできるか判定する
documentation_of: ../../daily/algorithm/ParityTargetRemovalGame.hpp
---

奇数・偶数の個数が与えられる。先手と後手が交互に一個除き、ちょうど $K$ 個を残す。先手は残りの和を奇数に、後手は偶数にすることを目指す。 双方最善の結果が奇数かを返す。

## API

`parity_target_removal_game(odd,even,k)`。個数は非負32ビット、残す個数は総数以下。

~~~cpp
#include "daily/algorithm/ParityTargetRemovalGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(parity_target_removal_game(2,1,1));
}
~~~

## 正当性と計算量

最後に選ぶ側は、両方の種類が残っていれば最終手で勝てる。同じ種類だけなら結果は既定：偶数のみなら偶数、奇数のみなら $K$ の偶奇である。相手が片方の種類を全て取り去れるかは自分の削除回数と在庫の比較で判定できる。両種類を残したい場合、自分の前半の手では個数の多い方を取り、相手が一方に集中しても最後の選択肢を保つ。

時間・空間 $O(1)$。
