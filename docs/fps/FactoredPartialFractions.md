---
title: 多項式べきの部分分数分解
documentation_of: ../../daily/fps/FactoredPartialFractions.hpp
---

## 問題

互いに素な多項式 $B_i$、正の整数 $e_i$、分子 $P$ に対し、$P/\prod_i B_i^{e_i}$ の多項式部分 $H$ と部分分数の分子 $C_{i,j}$ を求める。

$$\frac{P}{\prod_i B_i^{e_i}}
  =H+\sum_i\sum_{j=1}^{e_i}\frac{C_{i,j}}{B_i^j},
  \qquad \deg C_{i,j}<\deg B_i.$$

係数体は $\mathbb F_{998244353}$。分母因子は入力で与える。一次式・モニック・既約に限らず、ひとつの因子の中に重根があってもよい。

## API

- `FactoredPartialFractionPlan(factors)`：各 `Factor{base, order}` に対して、分母積と各因子べきにおける余因子の逆元を前計算する。定数因子、次数ゼロのべき（`order == 0`）、互いに素でない因子対は `invalid_argument`。
- `denominator()`：元のスケーリングのままの分母積を参照で返す。因子が空なら $1$。
- `decompose(p)`：`polynomial` が $H$、`numerators[i][j-1]` が $C_{i,j}$。ゼロ多項式は空の係数列を返す。同一の分母に対し何回でも呼べる。

## 計算量

分母の次数を $D$、因子数を $K$、$N=\max(D,\deg P,2)$ とする。$M(n)$ は長さ $n$ の畳み込み時間。

- 構築：$D\ge2$ で $O(M(D)\log D)$ 時間。保存領域は $K\ge2$ で $O(D\log K)$、単一の因子では $O(D)$。
- 分解：$O(M(N)\log N)$ 時間。各葉で分子を $B_i$ 進展開して、べきごとの分子を取り出す。
- $D,\deg P\le 2^{21}-1$。上限を超える入力は `length_error`。末尾のゼロを落として判定する。

## 使用例

~~~cpp
#include "daily/fps/FactoredPartialFractions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    using Plan = FactoredPartialFractionPlan;
    std::vector<Plan::Factor> f = { {Series{1,0,1},3}, {Series{0,1},2} };
    Plan plan(f);
    auto r = plan.decompose({0,0,1}); // x² / ((1+x²)³ x²)
    assert(r.polynomial.empty());
    assert(r.numerators[0][2] == Series{1}); // 1/(1+x²)³
    assert(r.numerators[1][0].empty());
}
~~~

[Library Checker の問題案 #505](https://github.com/yosupo06/library-checker-problems/issues/505) に対応する。公開ジャッジ問題ではない。
