---
title: 中国剰余定理・一次合同式
documentation_of: ../../daily/math/ChineseRemainder.hpp
---

複数の合同条件 $x\equiv r_i\pmod {m_i}$ に対して、すべてを満たす整数をひとつの剰余類として求める。
法は互いに素でなくてよい。加えて、一次合同式 $ax\equiv b\pmod m$ を1つの剰余類に変換できる。

## API

- `eez::daily::chinese_remainder(a,b)`：2個の `Congruence64{residue, modulus}` を併合する。
- `eez::daily::chinese_remainder(constraints)`：`std::span<const Congruence64>` を先頭から逐次併合する。空列の答えは $0\pmod 1$。
- `eez::daily::linear_congruence(a,b,m)`：$ax\equiv b\pmod m$ を解く。$g=\gcd(a,m)$ として、解が存在するとき返す法は $m/g$。$a=0$ で全整数が解なら $0\pmod1$ を返す。
- 結果は `status` と `value`。成功時の剰余は $[0,\text{modulus})$ に正規化され、返った剰余類はすべての解を表す。
  解なしは `inconsistent`、併合された法が符号付き64ビットに収まらなければ `overflow`。
  複数条件では最初の失敗を返すため、`overflow` 後の矛盾は判定しない。

法は正の `int64_t`。処理した条件の法が正でなければ `invalid_argument`。剰余・一次合同式の係数は `INT64_MIN` を含む `int64_t` 全域を使える。

## 計算量

1回の併合または一次合同式は、法の最大値 $M\ge2$ に対して $O(\log M)$ 時間。$M=1$ なら定数時間。
$Q$ 条件の列を併合する場合は最悪 $O(Q\log M)$ 時間。法がすべて1の場合は条件の個数に比例する。この場合の $M$ は、入力の法に加えて中間の併合結果の法も含む最大値。追加領域は $O(1)$。
積の剰余計算には繰り返し加算を使う。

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
