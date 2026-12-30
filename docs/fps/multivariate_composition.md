---
title: 多変数 FPS への多項式合成と Power Projection
documentation_of: ../../fast/fps/MultivariateComposition.hpp
---

1 変数多項式 $$F(t)$$ と多変数級数 $$G$$ に対して、
$$F(G)\bmod(x_0^{n_0},\ldots,x_{K-1}^{n_{K-1}})$$ の全係数を求める。
転置を使うと、重み付き係数和 $$\langle w,G^j\rangle$$ をまとめて計算できる。

## 使い方

例えば $$G=1+x+y$$ を $$F(t)=1+2t+3t^2$$ に代入し、$$x^2=y^2=0$$ とすると、
$$F(G)=6+8x+8y+6xy$$ となる。

```cpp
#include "fast/fps/MultivariateComposition.hpp"
#include <cassert>
int main() {
    using namespace eez::fast;
    using Vec = MultivariateCompositionPlan::Vec;
    Vec f{1,2,3}, g{1,1,1,0};
    auto h = multivariate_compose(f,g,{2,2});
    assert((h == Vec{6,8,8,6}));

    MultivariateCompositionPlan plan(g,{2,2});
    assert(plan.compose(f) == h);
    // [xy] G^j = j(j-1)
    assert((plan.project({0,0,0,1},5) == Vec{0,0,2,6,12}));
}
```

## API と制約

- C++20。名前空間は `eez::fast`。係数型は `eez::daily::ntt998::mint`（法 998244353）。
- `multivariate_compose(f,g,shape)` は合成を 1 回求める。外側の係数は昇冪順。空の多項式も可。
- `MultivariateCompositionPlan plan(g,shape)` は内側を固定する。軸長は正で順不同。$$N=\prod n_i\le 2^{19}$$。空の shape は定数 1 個を表す。
- `g`、重み、合成結果は長さ $$N$$。BoxSeries と同じく先頭の軸が最速で、添字は $$j_0+n_0(j_1+n_1(j_2+\cdots))$$。daily の MultivariateSeries は末尾の軸が最速なので注意。
- `plan.size()` は $$N$$、`plan.terms()` は $$D=1+\sum_i(n_i-1)$$。
- `plan.compose(f)` は前計算を再利用する。$$G(0)=0$$ なら先頭 $$D$$ 項だけを読む。定数項が非零なら外側全体を Taylor shift するので、移動前に打ち切らない。後者は長さ $$2^{22}$$ 以下。
- `plan.project(w,m)` は $$0\le j<m\le 2^{22}$$ について $$\sum_i w_i[G^j]_i$$ を返す。$$m=0$$ も可。
- 軸長・配列長の不整合は `std::invalid_argument`、上限超過は `std::length_error`。作業領域は軸数にも依存する。

## 計算方法

長さ 1 の軸を除き、軸長を昇順にする。先頭 $$i$$ 軸を 0 にした級数を $$G_i$$ とする。
$$P_i[u]=F^{(u)}(G_i)$$ を定数側から計算する。初期値は $$P_K[u]=u![t^u]F(t+G(0))$$。
軸 $$i$$ を戻すとき、$$H_i=G_i-G_{i+1}$$ の $$n_i$$ 乗は 0 なので、

$$
P_i[u]=\sum_{j=0}^{n_i-1} \frac{P_{i+1}[u+j]}{j!}H_i^j.
$$

右辺を残りの軸の打ち切り環上の 1 変数合成として CompositionPlan で処理する。
係数の積では、混合基数の各境界で添字を割った商の和を色にする。
添字の加算時に発生した繰り上がりの数だけ色がずれるので、同じ色の結果だけを残す。
合成用の軸は線形畳み込みの長さだけ確保する。

転置では重みを全軸で反転する。すると係数内積は積の最高次単項式の係数になり、
残りの軸での乗算には同じ積を使える。各段を逆順に転置し、最後に Taylor shift の転置を行う。

## 計算量

軸数を $$K$$、外側の長さまたは射影の出力長を $$M$$ とする。
構築は $$O(K+N\log^2 N)$$、合成・射影は各 $$O(N\log^2 N+M\log M)$$、
領域は $$O(N\log N+M)$$。$$G(0)=0$$ なら合成の $$M\log M$$ は不要で、射影では $$M$$ になる。

長さ 1 の軸を除いた後、段 $$i$$ で必要な導関数は $$c_i=1+\sum_{j<i}(n_j-1)$$ 個。
$$V_i=\prod_{j\ge i}n_j$$ とすると、段のコストは
$$O(c_i V_i(K-i)\log n_i\log N)$$。
昇順なので $$(K-i)\log n_i\le\log N$$。
さらに $$i\ge1$$ で $$c_iV_i\le i n_{i-1}V_i\le iN/2^{i-1}$$ だから全段の和は上記に収まる。

## 参考

- [zhoukangyang の解法（XMAS24C）](https://www.cnblogs.com/zkyJuruo/p/18809573)
- [nachia による導関数 DP の解説](https://scrapbox.io/nachia-cp/多変数FPS_in_多項式_O%28N%28log_N%29%5E2%29_時間（zhoukangyang_のブログより）)
- [Xmas Contest 2024 C — Compose Your Library](https://atcoder.jp/contests/xmascon24/tasks/xmascon24_c)
