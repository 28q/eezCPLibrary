---
title: 大きな階乗の素数法計算
documentation_of: ../../daily/math/PrimeFactorialIndex.hpp
---

## 問題

素数 \(p\) と上限 \(N<p\) が与えられる。指定した \(n\) に対して \(n!\bmod p\) を求める。

## API

`PrimeFactorialIndex<F>(prime,max_n,multiply), factorial(n)`

構築時の `prime` と `max_n` は `uint32_t`、照会の `n` は `uint64_t`。
型 $F$ は標数 $p$ の体。畳み込み関数は同じ体の係数列の通常の多項式積を返す。
素数でない法、$N\ge p$、または型と標数の不一致を基本検査で検出した場合は `std::invalid_argument`。
\(n\le N\) の照会が可能。\(n\ge p\) では 0 を返し、$N<n<p$ は `std::out_of_range`。$N=0$ でも $0!=1$ を返す。
\(B\) は \(\sqrt N\) 程度のブロック長。\(M(B)/B\) が非減少になる畳み込みを想定する。
照会はブロック末尾の乗算を含むため、大量の小さな照会には通常の階乗表が適する。

## 計算量

前処理 \(O(M(B)+B)\)、補助領域 \(O(B)\) と畳み込み領域、照会 \(O(B)\)。

## 使用例

~~~cpp
#include "daily/math/PrimeFactorialIndex.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
#include <vector>
int main() {
    namespace ntt=eez::daily::ntt998;
    const eez::daily::PrimeFactorialIndex<ntt::mint> index(ntt::mod,100,ntt::convolution);
    assert(index.factorial(5)==ntt::mint(120));
}
~~~
