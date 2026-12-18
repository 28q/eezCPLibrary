---
title: 区間篩・大きい区間の素数列挙
documentation_of: ../../daily/math/SegmentedPrimeSieve.hpp
---

非負整数の閉区間 $[L,R]$ に対して、その範囲に入る素数の判定表または昇順の素数列を求める。
$L$ が大きいときも $0$ から $L-1$ の判定表は作らない。

## API

- `eez::daily::SegmentedPrimeSieve(B)`：`uint32_t` の $B$ 以下の素数を前計算する。各非空照会で $B\ge\lfloor\sqrt R\rfloor$ が必要。`root_limit()` で $B$ を取得できる。
- `flags(L,R)`：非空区間の長さ $R-L+1$ を持つ `vector<bool>`。添字 $i$ は $L+i$ が素数かを表す。
- `primes(L,R)`：区間内の素数を昇順で返す。$L>R$ の空区間ではどちらも空。
- 区間端点は `uint64_t`。0と1は素数でない。$B$ の不足は `out_of_range`、判定表の幅が配列上限を超えると `length_error`。空区間では平方根の上限は検査しない。

## 計算量

$B\ge2$ の構築は $O(B(1+\log\log(B+2)))$ 時間。一時的な合成数表は $O(B)$ ビット、構築後は $B$ 以下の素数を `uint32_t` の列で保持する。
区間幅 $W=R-L+1$ の照会は $O(\pi(\sqrt R)+W(1+\log\log(R+3)))$ 時間、判定表は $O(W)$ ビット。
素数列も返す場合は列の分だけ別に領域を使う。照会ごとにその幅の判定表を作る。大きな範囲はメモリに収まる幅に分けて、同じ基底素数を再利用する。

~~~cpp
#include <cassert>
#include "daily/math/SegmentedPrimeSieve.hpp"
int main() {
    const eez::daily::SegmentedPrimeSieve sieve(1000);
    assert((sieve.primes(100, 110) == std::vector<std::uint64_t>{101,103,107,109}));
}
~~~
