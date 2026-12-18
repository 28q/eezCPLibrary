---
title: 石取りゲームの Grundy 数と周期
documentation_of: ../../daily/dp/SubtractionGameGrundy.hpp
---

## 問題

取り除ける石の個数集合と山の大きさが与えられる。最後に手を出せない側が負けるゲームの Grundy 数を求める。

## API

`SubtractionGameGrundy(moves,max_values), grundy(heap), period(), computed()`

正の移動量を指定する。複数の独立な山の勝敗は Grundy 数の XOR で判定できる。
周期が見つかった場合は `period()` が開始位置と周期長を返す。ハッシュが一致した窓は実際の値も比較するため、衝突だけで誤った周期を返さない。
周期を発見できず計算済みの前方部分を超える照会は例外。予算は計算する最大要素数であり、その範囲で周期が見つかる保証はない。
\(K\) は移動量の数、\(B\) は計算済み要素数、\(M\) は最大移動量、\(C\) は比較したハッシュ候補の組数。ハッシュ表の操作時間は平均で評価している。

[AtCoder Educational DP Contest K: Stones](https://atcoder.jp/contests/dp/tasks/dp_k) は、山が一つの場合の勝敗判定。

## 計算量

前処理 \(O(K\log(K+1)+BK+CM)\)、領域 \(O(B+K)\)、照会 \(O(1)\)。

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
