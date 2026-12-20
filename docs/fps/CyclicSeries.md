---
title: 巡回畳み込み・剰余別の個数・累乗と等比和
documentation_of: ../../daily/fps/CyclicSeries.hpp
---

## 問題

長さ K の列の和を N で割った余りごとに数える。円周上の移動を K 回繰り返す DP や、周期列をずらしたときの全内積にも使える。

## API

- `CyclicSeries c(N)` は $x^N=1$ として計算する。入力の長さは任意で、出力は長さ N。
- `c.fold(a)` は添字が同じ剰余の係数を合計する。`c.mul(a,b)` は巡回畳み込み。
- `c.correlate(a,b)` は両方を fold し、$\sum_j a_j b_{(j+i)\bmod N}$ を全 i について返す。
- `c.pow(a,K)` は $a^K$、`c.sum_powers(a,K)` は $1+a+\dots+a^{K-1}$。K は符号なし 64 bit 整数で、0 のとき後者は零列。
- `c.inv(a)` は巡回畳み込みの逆元。存在しない場合は `std::nullopt`。

## 計算量

各操作で入力の読み取りに線形時間かかる。追加領域は $O(N)$。
畳み込みと相関は $O(N\log(N+2))$ 時間。N が $998244352$ を割り切り、2 冪または $3N-2\le 2^{23}$ なら、
NTT または等比数列上の多点評価を使う。累乗と等比和は $O(N(\log(N+2)+\log(K+2)))$、逆元は $O(N\log(N+2))$ 時間。
その他の周期では累乗と等比和が $O(N\log(N+2)\log(K+2))$、逆元が $O(N\log^2(N+2))$ 時間。
周期は 1 以上 $2^{22}$ 以下、または $2^{23}$。各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/CyclicSeries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    CyclicSeries c(3);
    // 4 個の 0/1 の和を 3 で割った余り別に数える。
    assert(c.pow({1,1},4)==Series({5,5,6}));
    assert(c.sum_powers({0,1},7)==Series({3,2,2}));
}
~~~
