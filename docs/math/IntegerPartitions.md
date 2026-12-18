---
title: 整数分割の個数
documentation_of: ../../daily/math/IntegerPartitions.hpp
---

非負整数 $N$ に対して、和が $N$ になる正整数の多重集合の個数を求める。部分の最大値や個数で制限することもできる。

## API

- `partition_numbers(n,zero,one)`：各 $s\in[0,n]$ の無制限の分割数。
- `integer_partitions(n,b,zero,one)`：各 $s\in[0,n]$ の、使用する部分がすべて $b$ 以下である分割数。
- `integer_partitions_by_count(n,k,zero,one)`：$n$ の分割のうち部分がちょうど $i$ 個のものを、$i=0,\dots,\min(n,k)$ について返す。
- 空の多重集合を $0$ の分割1個と数える。無制限版は加算・減算、それ以外は加算のみを使う。すべての版で、入力した `zero` と `one` は係数型における0と1を指定する。
  固定幅整数で中間値や答えが範囲を超えないようにする。全APIで `n == SIZE_MAX` は `std::length_error`。

## 計算量

無制限版は五角数定理から $O(N\sqrt N)$ 時間。制限付き2種は上限を $K$ として $O(N(1+\min(N,K)))$ 時間。$K=0$ でも長さ $N+1$ の作業配列を初期化する。いずれも $O(N)$ 領域。

~~~cpp
#include "daily/math/IntegerPartitions.hpp"
#include <cassert>
int main() {
    const auto all = eez::daily::partition_numbers(5,0,1);
    const auto by_count = eez::daily::integer_partitions_by_count(5,5,0,1);
    assert(all[5] == 7 && by_count[2] == 2);
}
~~~
