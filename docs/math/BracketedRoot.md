---
title: 符号変化区間から実根を求める
documentation_of: ../../daily/math/BracketedRoot.hpp
---

## 問題

連続な実数値関数と両端で符号の異なる区間が与えられたとき、少なくとも一つの実根を含む狭い区間を求める。

## API

`bracketed_root(f, left, right, abs_tol=0, rel_tol=1e-12L, max_iterations=128)`:
有限な端点を昇順で渡す。端点で評価した値が0ならその一点の区間を返す。どちらも0でなく同符号なら `std::nullopt`。両端が同じときは評価は1回のみ。
関数は区間内で連続であり、すべての評価値は有限とする。非有限値の評価があれば `std::domain_error`。連続性は検査しない。
絶対許容誤差は有限かつ非負、相対許容誤差は $[0,1]$。端点・許容値が不正なら `std::invalid_argument`。上限0なら端点だけを評価し、初期の区間幅・中点による収束判定は行う。

結果の `left,right` は符号の異なる閉区間、または計算上0に達した一点。`best` は残った端点のうち絶対残差が小さい方（同値なら左）、`f_best` は符号付きの評価値、`evaluations` は評価回数。`converged` は次を満たすとき真。

- 計算上ゼロの標本を得た。
- 区間幅が $$\mathrm{abs\_tol}+\mathrm{rel\_tol}\max(\lvert a\rvert,\lvert b\rvert)$$ 以下になった。
- 浮動小数点の中点が端点と同じになった。

上限で打ち切った場合も最終区間を返すが converged は偽になりうる。
区間幅による停止は残差の小ささを保証しない。偶数重根など符号変化で検出できない根の探索ではない。

## 計算量

反復上限を $I$ とすると、関数評価は最大 $2+2I$ 回、追加空間は $O(1)$。
停止条件に達していなければ、各反復でまず二分する。その後、Ridder 補間の候補が新しい区間の内部にあるときだけ、さらに評価して縮める。

## 使用例

~~~cpp
#include "daily/math/BracketedRoot.hpp"
#include <cassert>
#include <cmath>
int main() {
    auto r=eez::daily::bracketed_root([](long double x){return x*x-2;},0,2);
    assert(r&&r->converged&&std::abs(r->best-std::sqrt(2.L))<1e-10L);
}
~~~
