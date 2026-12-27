---
title: 長さKの全窓で高々二色となる彩色を数える
documentation_of: ../../daily/algorithm/TwoColorsPerWindowWordCount.hpp
---

$N$ 個の位置を $C$ 色のいずれかで塗る。長さ $K$ の各連続区間に現れる色数が 2 以下となる色列の数を求める。

## API

`eez::daily::two_colors_per_window_word_count(n,k,colors)`

答えを $998244353$ で割った値。 $K>N$ なら該当する窓はなく制限なし。$N=0$ の空列は 1 通り。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoColorsPerWindowWordCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(two_colors_per_window_word_count(3,3,3)==21);
}
~~~

## 成立する理由

$N\ge K$ なら、長さ $K$ 未満の各区間も二色以下でなければならない。合法な接頭辞の末尾 $K-1$ 位置が二色なら次はその二色だけ、単色なら何色でもよい。単色末尾を1文字に縮めるとその個数を過去の DP から得られる。

**関連問題：** [ABC279G](https://atcoder.jp/contests/abc279/tasks/abc279_g)
