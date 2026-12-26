---
title: 同色両端の内部を塗って作れる配色の総数を求める
documentation_of: ../../daily/algorithm/EqualEndpointRepaintCount.hpp
---

同じ色の二点を選ぶと、その間の全点をその色に塗れる。この操作を任意回行って到達できる、異なる最終配色の個数を求める。

## API

`eez::daily::equal_endpoint_repaint_count(a, mod)`

配色数を指定された正整数で割った余り。操作列自体は数えない。 各色は任意の int。空列は一通り。非正の法は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 色数を $D$ として時間 $O(N\log(D+2))$、領域 $O(D)$。

## 使用例

~~~cpp
#include "daily/algorithm/EqualEndpointRepaintCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(equal_endpoint_repaint_count({1,2,1,2,2},1000000007)==3);
}
~~~

## 成立する理由

隣接同色は後で別の色に分かれないので一つに圧縮する。色 $c$ の末尾を追加すると、直前の点が元色のままの最終配色は従来の通り。一方で直前の点も $c$ になるには、直近の元の $c$ までの間を全て $c$ でつなぐ必要がある。後者は直近の $c$ で終わる接頭辞の配色と一対一で、両群は直前の色で区別できる。

**関連問題：** [AGC031B](https://atcoder.jp/contests/agc031/tasks/agc031_b)
