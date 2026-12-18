---
title: 中国剰余定理・一次合同式
documentation_of: ../../daily/math/ChineseRemainder.hpp
---

複数の合同条件 $x\equiv r_i\pmod {m_i}$ に対して、すべてを満たす整数をひとつの剰余類として求める。
法は互いに素でなくてよい。

## API

- `chinese_remainder(a,b)`：2個の `Congruence64{residue, modulus}` を併合する。
- `chinese_remainder(constraints)`：先頭から逐次併合する。空列の答えは $0\pmod 1$。
- `linear_congruence(a,b,m)`：$ax\equiv b\pmod m$ の解を求める。
- 結果は `status` と `value`。成功時の剰余は $[0,\text{modulus})$。
  解なしは `inconsistent`、併合された法が符号付き64ビットに収まらなければ `overflow`。
  複数条件では最初の失敗を返すため、`overflow` 後の矛盾は判定しない。

法は正の符号付き64ビット整数。それ以外の入力は符号付き64ビット全域でよい。

## 計算量

最大の法を $M\geq 2$ とすると、1回の併合・一次合同式は各 $O(\log M)$ 時間と $O(1)$ 追加領域。
積の剰余計算に繰り返し加算を使う。

~~~cpp
#include <cassert>
#include "daily/math/ChineseRemainder.hpp"
int main() {
    auto c = eez::daily::chinese_remainder({1,4},{3,6});
    assert(c.status == eez::daily::CRT64Result::Status::ok);
    assert(c.value.residue == 9 && c.value.modulus == 12);
    auto s = eez::daily::linear_congruence(4, 2, 6);
    assert(s.value.residue == 2 && s.value.modulus == 3);
}
~~~
