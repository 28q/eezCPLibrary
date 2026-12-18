---
title: 整数区間の素因数分解と乗法的関数
documentation_of: ../../daily/math/SegmentedMultiplicativeValues.hpp
---

## 問題

正整数の区間 \([L,R]\) と、素数冪での関数値が与えられる。区間内の各整数に対する素因数分解や乗法的関数の値を求める。

## API

`SegmentedMultiplicativeValues(root_limit), for_each_prime_power(L,R,visit), evaluate(L,R,one,prime_power)`

\(B\) は素数表の上限で、照会の \(\lfloor\sqrt R\rfloor\) 以上が必要。\(L>R\) なら空区間、0 を含む区間は対象外。
`visit(value,p,e)` は各値の素数冪ごとに呼び、同じ値の素因数は昇順。値 1 には呼ばれない。
`evaluate` は \(p^e\) での値の積を求める。関数値の型や中間積の幅は呼出側が選ぶ。
\(W\) は区間長、\(F\) は区間内の素因数の重複込み個数、\(\pi\) は素数計数関数。

## 計算量

前処理 \(O(B\log\log(B+3))\)、照会 \(O(W+\pi(\sqrt R)+F)\)、照会の追加領域 \(O(W)\)。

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
