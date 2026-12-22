---
title: 多項式列の一括積
documentation_of: ../../daily/fps/PolynomialProductMany.hpp
---

## 問題

複数の多項式と、必要なら係数数の上限 $$L$$ が与えられる。すべての積、または $$x^L$$ 未満の係数を求める。

## API

`polynomial_product_many(factors,multiply[,limit])`

低次から並べた係数の `std::vector<std::vector<F>>` を値渡しで受け取る。長さの短い因子から掛ける（元の入力順は保存しない）ので、係数環の乗法は可換とする。
コールバック `multiply(a,b)` は通常の線形積を返す。末尾の0を省略できるが、非零の低次項の切り捨てはできない。積を作ってから指定した上限に切り詰め、必要な末尾の0を補う。
`limit=0` または空の因子を含むなら空列。上限が正で因子がなければ `{1}`。定数因子はまとめてスカラー積にし、長さ2以上の因子が一つ以下なら畳み込みを呼ばない。
$$K$$ は因子数、$$N=K+\text{入力係数総数}$$、$$a,b$$ は各結合の入力長。$$M(s)$$ は出力長 $$s$$ の畳み込み時間。

## 計算量

$K\ge2$ では時間 $O(N+K\log K+\sum M(a+b-1))$。$K=1$ では畳み込みなしで $O(N)$ 時間、$K=0$ では定数時間。保持する係数の総数は $$O(N)$$。畳み込みの作業領域は別。コールバック自身が処理する長さは `limit` を超え得るので、使う畳み込みの最大長は別に確認する。

## 使用例

~~~cpp
#include "daily/fps/PolynomialProductMany.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
#include <vector>
int main() {
    namespace ntt=eez::daily::ntt998;
    const std::vector<std::vector<ntt::mint>> f{ {2},{1,1},{2,1} };
    assert(eez::daily::polynomial_product_many(f,ntt::convolution)==std::vector<ntt::mint>({4,6,2}));
}
~~~
