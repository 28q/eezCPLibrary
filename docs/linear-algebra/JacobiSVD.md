---
title: Jacobi 法による実行列の特異値分解
documentation_of: ../../daily/linear-algebra/JacobiSVD.hpp
---

## 問題

実矩形行列 \(A\) が与えられる。特異値と有効な特異ベクトルを求め、指定の右辺に対する最小ノルム最小二乗解を近似する。

## API

`JacobiSVD(columns,A[,options]), converged(), rank(), singular_values(), left_vectors(), right_vectors(), solve_least_squares(b)`

有限な \(m\times n\) 実行列を扱う。特異値列は降順で \(\min(m,n)\) 個、ベクトル列は数値ランク \(r\) 個を返す。
特異方向の切捨てには最大特異値に対する相対閾値を用いる。最小ノルム解は残った特異方向に対するもの。
$S$ は最終確認用の掃引も含む回数。反復上限で直交化できないときは `converged()=false` となり、解照会は例外を返す。
浮動小数点の近似。悪条件や閾値付近の厳密ランク判定は保証しない。

## 計算量

構築 $O(mn+Smn\min(m,n))$、領域 $O(mn)$。解の照会は階数 $r>0$ で $O((m+n)r)$、階数0では右辺を検査して零の解を返すため $O(m+n)$。幅0の構築は各行の幅の確認に $O(m)$、追加領域は定数。

## 使用例

~~~cpp
#include "daily/linear-algebra/JacobiSVD.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const eez::daily::JacobiSVD a(2,{ {1,1} });
    const auto x=a.solve_least_squares(std::vector<long double>{4});
    assert(a.rank()==1 && std::abs(x[0]-2)<1e-12L && std::abs(x[1]-2)<1e-12L);
}
~~~
