---
title: 上下限を越えない歩数固定の歩道数
documentation_of: ../../daily/math/IntervalWalkCount.hpp
---

## 問題

歩数 \(n\)、区間 \([0,H]\)、始点 \(a\) と終点 \(b\) が与えられる。各歩が \(+1\) または \(-1\) で全点が区間内にある歩道を数える。

## API

`interval_walk_count<T>(n,H,a,b,choose)`

4つの整数引数は `int64_t`。$n,H$ は0以上 `INT64_MAX/4` 以下、始点・終点は $[0,H]$ 内。違反すると `std::invalid_argument`。
`choose(n,k)` に $0\le k\le n$ の二項係数だけを問い合わせる。答えはコールバックに合わせて整数または剰余で計算できる。
係数型は0と1、加減算が必要。検査はコールバックの呼び出しより先。
距離や偶奇が合わない場合は0、高さ0では長さ0の歩道だけ1通り。これらの片付く場合は `choose` を呼ばない。
狭い区間で \(n\) が大きいと照会が増える。

## 計算量

二項係数照会 \(O(1+n/(H+2))\) 回、補助領域 \(O(1)\)

## 使用例

~~~cpp
#include "daily/math/IntervalWalkCount.hpp"
#include <cassert>
int main() {
    const auto c=[](long long n,long long k) {
        long long x=1;
        for(long long i=1;i<=k;++i) x=x*(n-i+1)/i;
        return x;
    };
    assert(eez::daily::interval_walk_count<long long>(4,2,0,0,c)==2);
}
~~~
