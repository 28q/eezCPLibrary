---
title: 適応 Simpson 法による数値積分
documentation_of: ../../daily/math/AdaptiveSimpson.hpp
---

## 問題

関数・積分区間・絶対誤差の目標に対して、定積分の近似値と誤差の推定値を求める。 端点を $a,b$ とすると対象は $$\int_a^b f(x)\,dx$$。

## API

`eez::daily::adaptive_simpson(f,a,b,eps,max_evaluations=100001,max_depth=40)`

- `value` は `long double` の近似値、`evaluations` は実際に行った関数評価回数。`estimated_error` は Richardson 差の絶対値の和。
- `converged` はすべての部分区間が局所的な誤差判定を通ったかを示す。深さ上限などで判定を通れなければ偽。評価回数不足や丸めによる細分不能で未確認の区間が残ると、誤差推定は $+\infty$。
- 端点と `eps` は有限で、`eps` は正、評価回数上限は3以上。違反は `invalid_argument`。標本値が非有限なら `domain_error`、近似計算が有限値に収まらなければ `overflow_error`。
滑らかで端点を含む評価が有限な関数向け。推定値は誤差の上界ではなく、狭いピークや振動を見逃しうる。既知の不連続点では呼出側で分割する。
$a>b$ なら向きを反転して値の符号を変える。$a=b$ では引数の検査後、関数を評価せず値0・誤差0・収束扱いを返す。

## 計算量

関数評価 $E$ 回に加え $O(E)$ 時間、追加領域は最大細分深さ $D>0$ で $O(D)$、細分しない場合は $O(1)$。長さ0なら定数時間・空間。

## 使用例

~~~cpp
#include "daily/math/AdaptiveSimpson.hpp"
#include <cassert>
#include <cmath>
int main() {
    const auto r = eez::daily::adaptive_simpson([](long double x) { return x*x; },0,1,1e-12L);
    assert(r.converged && std::abs(r.value - 1.0L/3) < 1e-12L);
}
~~~
