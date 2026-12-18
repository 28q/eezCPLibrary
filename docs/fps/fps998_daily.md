---
title: FPS 逆元と線形漸化式（daily）
documentation_of: ../../daily/fps/fps998.hpp
---

法 $998244353$ の係数列と打ち切り長に対して、形式的冪級数の逆元の先頭係数を求める。
また、線形漸化式の初期値・係数・添字に対して、その項を求める。

## API

名前空間は `eez::daily::fps998`。係数型は `mint`、入力列は `std::span<const mint>`。

- `inv(f,n)`：$f(x)g(x)\equiv1\pmod{x^n}$ を満たす長さ $n$ の係数列を返す。
  入力にない高次係数は0とみなす。`inv(f)` は $n=|f|$ とする。
  $n=0$ は入力にかかわらず空列を返す。$n>0$ で定数項がないか0なら `invalid_argument`、$n>2^{22}$ は `length_error`。
- `linear_recurrence(initial,c,k)`：0始まりで第 $k$ 項を `mint` で返す。
  `initial` と `c` は同じ正の長さ $d$。違反には `invalid_argument`。
  $a_i=\sum_{j=0}^{d-1}c_j a_{i-1-j}$ とし、`c[0]` を直前の項に掛ける。
  $k<d$ なら初期値をそのまま返す。それ以外では $d<2^{22}$ が必要で、違反には `length_error`。

## 計算量

$n>0$ の逆元は時間 $O(n\log(n+1))$、領域 $O(n)$。$n=0$ は定数時間。
漸化式の照会は $k<d$ なら $O(1)$、それ以外なら時間 $O(d\log(d+1)\log(k+1))$、領域 $O(d)$。

~~~cpp
#include "daily/fps/fps998.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    const mint f[]{1, -1};
    assert((inv(f, 3) == poly{1, 1, 1}));
    const mint initial[]{0, 1}, coefficients[]{1, 1};
    assert(linear_recurrence(initial, coefficients, 10).val() == 55);
}
~~~
