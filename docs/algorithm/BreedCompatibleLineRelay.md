---
title: 種類ごとの伝達制限の下で一列の受取人へ最少時間で伝言する
documentation_of: ../../daily/algorithm/BreedCompatibleLineRelay.hpp
---

## 問題

位置iからjへ伝えるには種類間の許可行列が真で時間は距離。多段中継で端から端へ伝える最少時間。

## API

`breed_compatible_line_relay(breed, allowed, max_states=5000000)`。ラベルは $[0,K)$、相手への伝達許可は $K\times K$ 二値行列。初めから同じ地点なら 0、到達不能なら `nullopt`。状態予算を超えれば `length_error`。

## 計算量

$N$ 地点、$K$ 種で時間・空間 $O(NK+K^2)$（行列の検査を含む）。

## なぜ正しいか

発信品種と現在位置を状態にする。送信中に左右の隣へ一歩進む操作の費用は 1、互換性がある現在地で実際の受取人に渡す操作は 0 で発信品種が切り替わる。任意の中継経路を同費用の状態経路に写せる。逆に状態経路の折り返しは二人の間の直進に短縮できる。終点は単に通過するだけでは受信にならず、終点品種へ渡せる状態の最小値を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BreedCompatibleLineRelay.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=breed_compatible_line_relay({0,1,2},{{0,1,0},{0,0,1},{0,0,0}});
    assert(a && *a==2);
}
~~~
{% endraw %}
