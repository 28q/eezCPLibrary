---
title: 二点による固定順の指定座標訪問の最短総移動距離
documentation_of: ../../daily/algorithm/TwoCourierRequests.hpp
---

## 問題

数直線上の2人の初期位置と依頼地点列が与えられる。各依頼でどちらか1人をその地点に移し、順に全依頼を処理する最小総移動距離を求める。

## API

`two_courier_requests(a,b,requests)` は最小総移動距離を返す。

座標は int32_t。依頼の順序は変更不可。担当者、移動時刻、担当の交代回数は返さない。空なら0。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

直前に動いた人の位置は既知なので、待機中の人の位置だけをDPで持つ。同じ人を続けて動かす費用は全状態共通。交代は「DP値＋待機位置までの距離」の最小を調べて、直前の位置1点だけを更新すればよい。絶対値を左右に分け、2本のFenwick木の最小で求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoCourierRequests.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> req{2,8,3};
    assert(two_courier_requests(0,10,req)==5);
}
~~~
{% endraw %}
