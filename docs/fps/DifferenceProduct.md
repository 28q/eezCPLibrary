---
title: 添字順を保った全ペアの差の積 (Difference Product)
documentation_of: ../../daily/fps/DifferenceProduct.hpp
---

列 $a_0,\ldots,a_{N-1}$ に対し、元の添字順で $\displaystyle\prod_{0\le i<j<N}(a_i-a_j)$ を求める。
例えば $[1,3,2]$ の答えは $(-2)(-1)(1)=2$。異なる添字を一度交換すると、積の符号が反転する。

## API

| 呼び出し | 意味 |
| --- | --- |
| `difference_product(a)` | `ntt998::mint` の列を受け取り、$998244353$ を法とした値を返す |
| `difference_product(a, zero, one, convolve)` | 指定した可換環での値を返す。素数法である必要はない |
| `tree.difference_product()` | 構築済みの [PolynomialPointTree](https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPointTree.hpp.html) の登録順のまま求める |

- `a` は読み取り専用。入力の並べ替えは行わない。$N<2$ なら空積 $1$、同じ値が2個以上あれば $0$。
  合成数法では、値がすべて異なっていても積が $0$ になることがある。
- 汎用版の係数型は加算・減算・乗算・等値比較に対応するもの。
  `convolve(a,b)` は2つの `std::span<const T>` に対して完全な畳み込みを返す。
  末尾がゼロでも長さは `a.size()+b.size()-1`。呼び出し側で係数演算と畳み込みの精度・範囲を保証する。

```cpp
#include "daily/fps/DifferenceProduct.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using eez::daily::difference_product;
    using eez::daily::ntt998::mint;
    std::vector<mint> a{1, 3, 2};
    assert(difference_product(a).val() == 2);
    std::swap(a[0], a[1]);
    assert(difference_product(a) == mint(-2));
}
```

## 計算量

サイズ $k$ の畳み込み時間を $M(k)$ とし、$M(k)/k$ が非減少なら、
$N\ge 2$ で時間 $O(M(N)\log^2 N)$。法 $998244353$ の既定版では $O(N\log^3 N)$。
畳み込み作業領域を除くと、積木の領域は $O(N\log N)$、計算の一時領域は $O(N)$。
$N<2$ の呼び出しは定数時間・定数領域。単発の `difference_product` は $N\le 32$ で積木を構築せず、差を直接掛ける。

列を前半と後半に分け、片側だけに含まれるペアを再帰で計算する。
後半の一次因子の積を $P_R(X)=\prod_{j\in R}(X-a_j)$ とすると、
左右をまたぐペアの積は $\prod_{i\in L}P_R(a_i)$。
前半の積木上で $P_R$ の剰余を伝播させ、その評価値を掛ける。
多点評価を分割の各階層で行うので、単独の多点評価に比べて対数因子が1個増える。
除数は常にモニックなので、係数環の逆元は使わない。

[Library Checker の提案 #1417](https://github.com/yosupo06/library-checker-problems/issues/1417) と同じ積。
提案の範囲は $N\le 2^{17}$。公式問題としての verify ではなく、独立テストで検証する。
