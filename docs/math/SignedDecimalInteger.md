---
title: 符号付き多倍長整数
documentation_of: ../../daily/math/SignedDecimalInteger.hpp
---

10進文字列として与えられた整数について、正確な大小比較・符号反転・加減乗算、および1ワード整数による除算を行う。

## API

- `SignedDecimalInteger()` は0。`SignedDecimalInteger(s)` は `string_view` の10進文字列を読む。先頭の `+`・`-`、前置きの0を許す。
  空白や桁区切りは無視しない。数字以外の文字や、数字がない入力には `std::invalid_argument`。
- `str()` は先頭ゼロや正の符号を付けない10進表現。入力が `-0` でも出力は `"0"`。`+`、`-`、`*`、比較が可能。
- `divmod(d)` は正の32ビットの $d$ で割った商と余り。商は零への丸め。余りは `int64_t` で、0でなければ被除数と同じ符号。$d=0$ は `std::invalid_argument`。多倍長の除数には対応しない。

## 計算量

10進 $9$ 桁を1ワードとして保持する。ワード数を $N,M$ とすると、加減比較は $O(N+M)$、乗算は筆算で $O(NM)$、1ワード除算は $O(N)$。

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
