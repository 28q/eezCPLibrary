---
title: 約数変換・GCD / LCM 畳み込み
documentation_of: ../../daily/convolution/DivisorConvolution.hpp
---

## API

- `divisor_transform<Inverse=false>(a,kind)`：密な配列の in-place 変換。
  `a[d-1]` が正整数 d の値です。`DivisorFold::gcd` は倍数和、
  `DivisorFold::lcm` は約数和を取ります。`Inverse=true` は逆変換です。
- `divisor_convolution(a,b,kind)`：等長の密な配列を畳み込みます。
  LCM が配列長を超える組は出力対象外です。空配列も使えます。
- `DivisorLattice(q,max_entries=1'000'000)`：正の64ビット q の約数上の再利用可能な変換。
  `divisors()` の順序は混合基数順で、昇順ではありません。`index(d)` は正確な位置を返し、
  約数でない d には例外を投げます。`transform<Inverse>(a,kind)` と
  `convolution(a,b,kind)` には約数と同じ件数の配列を渡します。

加減算は可換な加法群を、畳み込みの乗算は分配則を満たす必要があります。
乗算に可換性は不要で、左配列の値を右配列の値より先に掛けます。
密変換は O(N log log N)（小さい N は定数時間）、
圧縮変換は q の素因数分解を除いて O(τ(q)ω(q)) 回の演算です。

```cpp
#include <cassert>
#include "daily/convolution/DivisorConvolution.hpp"
int main() {
    using namespace eez::daily;
    const DivisorLattice ds(8);
    assert(ds.divisors()[ds.index(4)] == 4);
    const auto f=divisor_convolution(std::vector<int>{2,3},std::vector<int>{5,7},DivisorFold::gcd);
    assert(f[0]==39 && f[1]==21);
}
```
