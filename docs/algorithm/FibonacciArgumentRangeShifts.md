---
title: 添字列へ区間加算してフィボナッチ値の区間和を答える
documentation_of: ../../daily/algorithm/FibonacciArgumentRangeShifts.hpp
---

列の自由な区間の添字を同じ非負整数だけ増やす。現在の $F_{a_i}$ の指定区間にわたる和を法 $M$ で求める。

## API

`eez::daily::FibonacciArgumentRangeShifts(indices,mod); shift(l,r,delta); sum(l,r)`

区間加算と半開区間和。添字を展開せず、累積シフトが64ビットを超えても判定できる。 $F_0=0,F_1=1$。初期添字と一回の増分は uint64_t、法は正の int で素数不要。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 初期化 $O(64N)$、更新 $O(64+\log N)$、和 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/FibonacciArgumentRangeShifts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    FibonacciArgumentRangeShifts f({0,1,2},10); f.shift(0,3,2); assert(f.sum(0,3)==6);
}
~~~

## 成立する理由

各区間に $F_t,F_{t+1}$ の和ベクトルを保存する。添字の加算は同じ二次行列の冪を全てのベクトルに掛ける線形写像であり、和にもそのまま作用する。作用を行列として合成すれば、実際の巨大な添字は不要。

**関連問題：** [CF718C](https://codeforces.com/contest/718/problem/C)
