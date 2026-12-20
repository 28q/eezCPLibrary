---
title: 多点評価・補間・転置 Vandermonde・Cauchy 行列
documentation_of: ../../daily/fps/PointPlan.hpp
---

## 問題

固定した点列で多項式を繰り返し評価する。点ごとの重みから全次数の累乗和を求める。
逆に、最初の N 個の累乗和から各点の重みを復元する。法は 998244353。

## API

- `PointPlan a(x)` は点列 x の積木を構築する。`a.product()` は $\prod_i(X-x_i)$。
- `a.evaluate(f)` は各点での値、`a.interpolate(y)` は値から復元した長さ N の係数列。
- 一回だけ使うなら `from_roots(x)`, `multipoint_eval(f,x)`, `interpolate(x,y)`。
- `a.transpose(w,m)` は $s_k=\sum_i w_i x_i^k$ を $0\le k<m$ について返す。$0^0=1$。
- `a.interpolate_transpose(s)` は長さ N の s から上の w を求める。両方の補間で x の重複は禁止。
- `PointPlan b(y)` に対し `a.cauchy_apply(b,w)` は $C_{ij}=1/(x_i-y_j)$ として Cw を返す。
  長方形も可。x と y に共通の点があってはならない。
- `a.cauchy_solve(b,r)` は Cw=r を解く。正方かつ全点が互いに異なる場合に使える。
  条件違反やサイズ不一致は `std::invalid_argument`。

## 計算量

点数・入出力長の最大を L とすると構築と各演算は $O(L\log^2 L)$ 時間、$O(L\log L)$ 領域。
`product()` の取得は $O(N)$。各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/PointPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    PointPlan a({0,2,3});
    Series w{7,1,2};
    auto s=a.transpose(w,3);
    assert(s==Series({10,8,22}));
    assert(a.interpolate_transpose(s)==w);
    PointPlan b({1,4,5});
    assert(a.cauchy_solve(b,a.cauchy_apply(b,w))==w);
}
~~~
