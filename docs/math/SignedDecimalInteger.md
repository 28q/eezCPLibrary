---
title: 符号付き多倍長整数
documentation_of: ../../daily/math/SignedDecimalInteger.hpp
---

10進文字列として与えられた整数について、正確な大小比較・符号反転・加減乗算、および1ワード整数による除算を行う。

## API

- `SignedDecimalInteger(s)` は先頭の符号と零を許す。非数字や数字のない入力は例外。
- `str()` は正規化した10進表現。`+`、`-`、`*`、比較が可能。
- `divmod(d)` は正の32ビットの $d$ で割った商と余り。商は零への丸め、余りの符号は被除数側。

## 計算量

10進 $9$ 桁を1ワードとして保持する。長さを $N,M$ とすると、加減比較は $O(N+M)$、乗算は筆算で $O(NM)$、1ワード除算は $O(N)$。

~~~cpp
#include "daily/math/SignedDecimalInteger.hpp"
#include <cassert>
int main() {
    using B=eez::daily::SignedDecimalInteger;
    const B a("-100000000000000000000"),b("7");
    assert((a+b).str()=="-99999999999999999993");
    const auto [q,r]=b.divmod(3);
    assert(q.str()=="2" && r==1);
}
~~~
