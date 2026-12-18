---
title: 石取りゲームの Grundy 数と周期
documentation_of: ../../daily/dp/SubtractionGameGrundy.hpp
---

## 問題

取り除ける石の個数集合と山の大きさが与えられる。最後に手を出せない側が負けるゲームの Grundy 数を求める。

## API

`SubtractionGameGrundy(moves,max_values), grundy(heap), period(), computed()`

移動量は `std::vector<std::uint64_t>`。並び順・重複は無視する。移動量0と予算0は `std::invalid_argument`。手が一つもなければ全ての山で Grundy 数0、周期情報は `{0,1}`。複数の独立な山の勝敗は Grundy 数の XOR で判定できる。
周期が見つかった場合は `period()` が0始まりの開始位置と正の周期長を返す。最小の周期や最も早い開始位置は保証しない。ハッシュが一致した窓は実際の値も比較するため、衝突だけで誤った周期を返さない。
`computed()` は山0から計算済みの要素数。`grundy(heap)` の山サイズは `std::uint64_t`。未発見（`period()==std::nullopt`）のときに計算済み範囲外を照会すると `std::out_of_range`。予算内で周期を見つける保証はない。
\(K\) は重複を含む入力移動量の数、\(B\) は計算済み要素数、\(M\) は最大移動量、\(C\) は比較したハッシュ候補の組数。ハッシュ表の操作時間は平均で評価している。

[AtCoder Educational DP Contest K: Stones](https://atcoder.jp/contests/dp/tasks/dp_k) は、山が一つの場合の勝敗判定。

## 計算量

移動量がある場合の前処理 \(O(K\log(K+1)+BK+CM)\)、領域 \(O(B+K)\)、照会 \(O(1)\)。ハッシュ窓は最大移動量 \(M\) が予算以下のときだけ構成する。

## 使用例

~~~cpp
#include "daily/dp/SubtractionGameGrundy.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::SubtractionGameGrundy game({1,2,3},100);
    assert(game.period() && game.grundy(1000000000)==0);
}
~~~
