---
title: 重み付き抽選で球を一個ずつ追加した後の、箱内個数の積の期待値を求める
documentation_of: ../../daily/algorithm/RandomBoxProductGrowth.hpp
---

各箱の初期個数と抽選重みがあり、各回独立に重み比例で一箱を選んで一個足す。 指定回数後の全箱の個数の積の期待値を法998244353で返す。

## API

`random_box_product_growth(initial,weights,k)`。同じ長さ1〜3000、初期数・重みは非負32ビット。重み総和は法の倍数不可、回数は非負64ビット。

~~~cpp
#include "daily/algorithm/RandomBoxProductGrowth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,3},w{1,0};assert(random_box_product_growth(a,w,4)==18);
}
~~~

## 正当性と計算量

各箱の個数を初期値と抽選回数の和として積を展開する。選ばれた $j$ 箱ごとに別々の時刻を指定する方法が $(K)_j$ 個あるので、確率 $p_i$ に対し $\prod_i(A_i+p_i z)$ の $j$ 次係数に $(K)_j$ を掛けて合計する。

箱数 $N$、$J=\min(N,K)$ に対して時間 $O(N(J+1))$、空間 $O(J)$。
