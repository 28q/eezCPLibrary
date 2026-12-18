---
title: スターリング数の1行
documentation_of: ../../daily/math/StirlingNumbers.hpp
---

非負整数 $n$ に対して、$n$ 要素の順列の巡回数別個数、または集合分割のブロック数別個数を求める。

## API

- `stirling_row(n,kmax,kind,zero,one)`：添字 $0$ から $\min(n,k_{\max})$ までを返す。
- `StirlingKind::unsigned_first` は巡回数別の個数。`signed_first` はそれに $(-1)^{n-k}$ を掛ける。
- `StirlingKind::second` は空でない無順序ブロックへの分割数。
- $n=0$ では `[one]`、$n>0$ なら添字0は `zero`。
`zero` と `one` を係数型の0と1として渡す。符号なし第1種と第2種でも、ループカウンタを係数型で更新するため減算演算が必要。除算・逆元は不要。

## 計算量

$K=\min(n,k_{\max})$ として 非空入力は $O(n(1+K))$ 環演算、$O(1+K)$ 領域。第1種・第2種の漸化式を大きい添字から更新する。$K=0$ でも $n$ 回の更新がある。$n=0$ は定数時間。

~~~cpp
#include "daily/math/StirlingNumbers.hpp"
#include <cassert>
int main() {
    using eez::daily::StirlingKind;
    const auto s=eez::daily::stirling_row(4,3,StirlingKind::second,0,1);
    assert(s[2] == 7 && s[3] == 6);
}
~~~
