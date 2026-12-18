---
title: 区間篩・大きい区間の素数列挙
documentation_of: ../../daily/math/SegmentedPrimeSieve.hpp
---

整数区間 $[L,R]$ に対し、区間内の素数を求める。
$L$ が大きいときも $0$ から $L-1$ の判定表は作らない。

## API

- `SegmentedPrimeSieve(B)`：$B$ 以下の素数を前計算する。照会する全区間で $B\ge\lfloor\sqrt R\rfloor$ が必要。
- `flags(L,R)`：長さ $R-L+1$ のビット配列。添字 $i$ は $L+i$ が素数かを表す。
- `primes(L,R)`：区間内の素数を昇順で返す。$L>R$ の空区間ではどちらも空。
- 区間端点は符号なし64ビット。$0$ と $1$ は素数でない。$B$ が不足すると `std::out_of_range`。

## 計算量

構築は $O(B\log\log B)$ 時間・$O(B)$ 領域。
区間幅 $W=R-L+1$ の照会は $O(\pi(\sqrt R)+W(1+\log\log(R+3)))$ 時間、判定表は $O(W)$ ビット。
素数列も返す場合は列の分だけ別に領域を使う。実際に保持できる幅に区切って照会する。

~~~cpp
#include <cassert>
#include "daily/math/SegmentedPrimeSieve.hpp"
int main() {
    const eez::daily::SegmentedPrimeSieve sieve(1000);
    assert((sieve.primes(100, 110) == std::vector<std::uint64_t>{101,103,107,109}));
}
~~~
