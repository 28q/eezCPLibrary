---
title: 各 i へ全 j<i の正の要素から1ずつ移送する最終列
documentation_of: ../../daily/algorithm/ComingOfAgeStoneGifts.hpp
---

非負整数列 A を先頭から順に処理する。位置 i を処理するとき、各 j<i で A[j]>0 を満たす要素から1を減らし、その分を A[i] に加える。全位置を処理した後の列を求める。

## API

`eez::daily::coming_of_age_stone_gifts(stones)`

全員の最終個数を `int64_t` の列で返す。 初期個数は非負。贈与は後続の成人時だけ。新成人はその回の贈与元にはならない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ComingOfAgeStoneGifts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=coming_of_age_stone_gifts({5,0,9,3}); assert((p==std::vector<std::int64_t>{2,0,10,5}));
}
~~~

## 成立する理由

自分の成人以後に新たな石を受け取らないため、所持数と残りの人数の小さい方だけ、直後の連続した人に贈る。その加算を開始・終了イベントに分ける。

**関連問題：** [ABC388D](https://atcoder.jp/contests/abc388/tasks/abc388_d)
