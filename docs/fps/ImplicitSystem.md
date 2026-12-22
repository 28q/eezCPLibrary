---
title: 連立非線形方程式と連立微分方程式を自動微分で解く
documentation_of: ../../daily/fps/ImplicitSystem.hpp
---

## 問題

複数の母関数が互いに依存する方程式から、各母関数の先頭 n 項を求める。
定数項と式を与えると、必要なヤコビ行列を自動微分で計算し、Newton 法で精度を倍化する。

## API

名前空間は `eez::daily::fps998`。法 998244353。initial は各未知関数の定数項を並べた非空の `Series`。
連立用 f(x,y) は `SeriesJet` と `JetVector` を受け取り、式の値を `JetVector` で返す。単一式は両引数・戻り値とも `SeriesJet`。

- `implicit_system(f,initial,n)` は $F(x,y)=0$ を解く。f には左辺から右辺を引いた式を渡す。正の精度では $F(0,y_0)=0$ で、y に関するヤコビ行列の定数項が正則であること。条件を満たさないときは例外。
- `implicit_series(f,y0,n)` は同じ条件で未知関数が 1 個のときに使う。
- `ode_system(f,initial,n)` と `ode_auto(f,y0,n)` はそれぞれ連立と単一の $$y'=F(x,y)$$ を解く。f は右辺だけを返す。ヤコビ行列の正則性は不要。
- `linear_ode_system(A,b,initial,n)` は $$y'=A(x)y+b(x)$$ を直接解く。A は `SeriesMatrix`、b は `SeriesVector`。A の零成分は空列でもよい。
- `series_jacobian(f,y,n)` は `SeriesVector` の y における値とヤコビ行列の組。行が式、列が変数。式の数と変数の数が違ってもよい。

式は初期値の近くで展開可能で、各精度で同じ式を評価すること。微分項や未来の係数を参照しない。x 以外の既知の級数には `SeriesJet::constant(a,x.size())` が使える。

## 計算量

未知関数の個数を d、$M(n)=O(n\\log n)$ とする。
式と偏微分の評価費用を除き、連立陰関数は $O(d^3 M(n))$ 時間、連立 ODE は $O(d^2 M(n)\\log n)$ 時間、追加領域はいずれも $O(d^2n)$。精度倍化ごとに式を 1 回評価する。
単一式は評価費用を除き $O(M(n))$ 時間。線形 ODE は非零行列成分 E に対し、入力を各 n 項まで読む処理を除き $O(dn+E M(n)\\log n)$ 時間。
n は $2^{22}$ 以下、式内の各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/ImplicitSystem.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    auto tree=implicit_series([](const SeriesJet& x,const SeriesJet& y) {
        return y-1-x*y*y;
    },1,6);
    assert(tree==Series({1,1,2,5,14,42}));
    auto z=ode_system([](const SeriesJet&,const JetVector& y) {
        return JetVector{y[1],-y[0]};
    },{0,1},8);
    assert(z[0]==sincos({0,1},8).first);
}
~~~
