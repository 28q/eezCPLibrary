---
title: 非零項が少ない形式的冪級数の演算
documentation_of: ../../daily/fps/SparseFormalPowerSeries.hpp
---

## 問題

次数と係数の疎な列が与えられる。元の冪級数の逆元・対数・指数・冪・平方根を先頭 \(N\) 項まで求める。

## API

`SparseFormalPowerSeries<F>(terms), inverse(n), logarithm(n), exponential(n), power(k,n), square_root(n,choose)`

項は `(次数, 係数)` を次数の厳密昇順で渡す。係数 0 は無視し、出力は密な列。
逆元・対数・指数の定数項はそれぞれ単元、1、0 が必要。冪は非負の整数指数を取り、0 乗は 1。
平方根はスカラーの根の選択関数を取り、非自明な場合は法で 2 が単元であることが必要。奇数の先頭次数や根なしは `nullopt`。
逆元以外の一般の場合は、必要次数までの正整数および正規化に使う先頭係数が単元であることを要求する。\(S\) は入力項数、整数冪では先頭係数の累乗の \(O(\log(k+2))\) を別途要する。

## 計算量

時間 \(O((N+1)(S+1))\)、領域 \(O(N+S)\)

## 使用例

~~~cpp
#include "daily/fps/SparseFormalPowerSeries.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>
int main() {
    using F=eez::daily::ModInt<101>;
    using FPS=eez::daily::SparseFormalPowerSeries<F>;
    const std::vector<FPS::Term> terms{ {0,1},{2,1} };
    const auto g=FPS(terms).power(2,5);
    assert(g==std::vector<F>({1,0,2,0,1}));
}
~~~
