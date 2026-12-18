---
title: 重み付き二乗誤差の単調回帰
documentation_of: ../../daily/optimization/IsotonicL2.hpp
---

## 問題

観測列 \(y_i\) と正の重み \(w_i\) が与えられる。単調な列 \(x_i\) のうち \(\sum_i w_i(x_i-y_i)^2\) を最小にするものを求める。

## API

`isotonic_l2(values[,weights,nondecreasing])`

既定は非減少。第三引数を偽にすると非増加。重みを省略するとすべて 1。
`values` は当てはめた列、`blocks` は半開区間と、それぞれに共通の値。
入力は有限な `long double`。比を正規化した重みが 0 に丸められた場合は例外。結果は浮動小数点の近似。

## 計算量

時間・領域 \(O(N)\)

## 使用例

~~~cpp
#include "daily/optimization/IsotonicL2.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<long double> y{3,1,4},w{1,3,1};
    const auto got=eez::daily::isotonic_l2(y,w);
    assert(std::abs(got.values[0]-1.5L)<1e-12L && got.values[0]==got.values[1]);
}
~~~
