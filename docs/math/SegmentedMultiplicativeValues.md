---
title: 整数区間の素因数分解と乗法的関数
documentation_of: ../../daily/math/SegmentedMultiplicativeValues.hpp
---

## 問題

正整数の区間 $$[L,R]$$ と、素数冪での関数値が与えられる。区間内の各整数に対する素因数分解や乗法的関数の値を求める。

## API

- `SegmentedMultiplicativeValues(root_limit)`：$B=\texttt{root_limit}$ 以下の素数を前処理する。$B$ は符号なし32ビット。
- `for_each_prime_power(L,R,visit)`：値 $v$ に素数 $p$ が指数 $e$ で現れるごとに `visit(v,p,e)` を1回呼ぶ。同じ $v$ の素因数は昇順だが、異なる $v$ の呼び出しは混ざる。$v=1$ に対しては呼ばない。
- `evaluate(L,R,one,prime_power)`：`one` を初期値として、右から `prime_power(p,e)` を掛けた結果を `out[v-L]` に格納する。$v=1$ の結果は `one`。型と中間積の表現範囲は呼び出し側で管理する。

$L,R$ は符号なし64ビット。$L>R$ は空区間として扱う。空でなければ $L=0$ は `std::invalid_argument`、$\lfloor\sqrt R\rfloor>B$ は `std::out_of_range`。
区間長が内部配列の上限を超えると `std::length_error`。

## 計算量

前処理の時間は $O(B\log\log B)$（$B\ge4$）、一時領域は $O(B)$、前処理後に保持する素数表は $O(\pi(B))$。
照会の時間は $O(W+\pi(\sqrt R)+F)$、追加領域は $O(W)$。
$W$ は区間長、$F$ は素因数の重複込み個数、$\pi$ は素数計数関数。
コールバックや乗算が定数時間でない場合、その実行費用は別途加える。

## 使用例

~~~cpp
#include "daily/math/SegmentedMultiplicativeValues.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::SegmentedMultiplicativeValues sieve(100);
    const auto phi=sieve.evaluate<std::uint64_t>(35,36,1,[](auto p,unsigned e) {
        auto r=p-1;
        for(unsigned j=1;j<e;++j) r*=p;
        return r;
    });
    assert(phi[0]==24 && phi[1]==12);
}
~~~
