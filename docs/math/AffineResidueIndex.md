---
title: 一次剰余列の順位・最小値
documentation_of: ../../daily/math/AffineResidueIndex.hpp
---

非負整数 $n,a,b$ と正整数 $m$ に対して、列 $r_i=(ai+b)\bmod m$（$0\le i<n$）を生成せずに、剰余の最小値・順位・出現添字を求める。
添字・係数・法はすべて符号なし64ビットです。内部積には符号なし128ビット整数を使います。

## API

- `AffineResidueIndex(n,m,a,b)`：`m==0` は `std::invalid_argument`。$a,b$ は構築時に正規化され、$n=0$ も可。
- `size()`：列長。
- `minimum()`：最小の剰余。空列では `nullopt`。
- `count_below(t)`：剰余が `t` 未満の添字の個数。`t>=m` なら列長。
- `kth(k)`：`(剰余, 添字)` の辞書順で0始まりの第 `k` 要素。
  結果は `{value, index}`、範囲外では `nullopt`。
- `occurrences(value)`：剰余が `value` となる添字を
  `{first, period, count}` で返します。添字は `first+j*period`（`0<=j<count`）。
  一致なし・$\mathrm{value}\ge m$ なら `std::nullopt`。`period` は一致が1個でも $m/\gcd(a,m)$。引数を法で再正規化しない。

## 計算量

前処理と追加領域は $O(1)$。$m\ge2$ では最小値・順位・出現の圧縮表現は $O(\log m)$、第 $k$ 要素は $O((\log m)^2)$。$m=1$ はいずれも定数時間。

順位は、切片に `m-t` を足した前後で床の値が1増える添字を
床関数の和の差で数えます。出現添字は一次合同式の解です。
最小値はまず列を必要に応じて逆順にして傾きを法の半分以下にします。
増加区間の先頭だけを見ると、同じ問題が元の傾きを新しい法とする列に移るため、
1段ごとに法が半分以下になります。

```cpp
#include <cassert>
#include "daily/math/AffineResidueIndex.hpp"

int main() {
    const eez::daily::AffineResidueIndex seq(5, 7, 3, 2); // 2, 5, 1, 4, 0
    assert(seq.minimum() == 0);
    assert(seq.count_below(3) == 3);
    assert(seq.kth(1)->index == 2);
    assert(seq.occurrences(5)->first == 1);
}
```
