---
title: 有限 Euler 積の係数・指数感度・選択個数の総和
documentation_of: ../../fast/fps/EulerProduct.hpp
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 品物の種類ごとに重み w と個数上限 c が与えられます。基本の因子は 1+x^w+…+x^(wc) です。

### 求めるもの

- 全因子の積を次数 n まで求めます。係数は合計重み別の組合せ数です。
- 各係数に報酬を付ける場合は、品物の種類ごとの選択個数の報酬付き総和も求められます。

## 制約（適用条件）

- 正確な体を使い、n! が可逆であること（正標数なら標数 > n）。
- 報酬付きの選択個数は、重み w を掛けた値ではありません。指数感度とは別の出力です。

## API

- `eez::fast::EulerProduct<F,Conv>(n,factors,conv)`。 `Factor{weight,cap,multiplicity}` は $w_i,c_i,a_i$ に対応。 $n\ge0$、$w_i>0$、$c_i$ は `std::uint64_t`（`UINT64_MAX` 可）、$a_i$ は体の元で、非負整数に限らない。 $w_i>n$ の因子は打ち切り範囲で 1。
- `coefficients()` は長さ $n+1$ の低次順係数（const 参照）。`pullback(reward)` は同長の低次順報酬に対し、因子と同じ順序で `Response{multiplicity,usage}` を返す。
- `multiplicity` は各因子の指数の微分 $\langle\mathrm{reward},G\log S_i\rangle$。 `usage` は因子内の $x^{w_i}$ を $t_i x^{w_i}$ に置き換えた $t_i=1$ での微分。整数の多重度ならそのグループの**選択個数**の報酬付き総和で、重み $w_i$ 倍はしない。形式的には $\langle\mathrm{reward},G a_i(\sum_j j x^{jw_i})/S_i\rangle$ 。
- `static factorize(coeff,conv)` は定数項 1 の級数を、打ち切り範囲で一意の無制限 Euler 積 $\prod_{d=1}^n(1-x^d)^{-e_d}$ に変換する。返り値は長さ $n+1$、$e_0=0$。元の有限因子リストの逆変換ではない。
- 正確な体で整数からの構築、加減乗算・等値比較・非零元の逆元が必要。 $n!$ は可逆（従って正標数なら $n$ より大きい）。 `Conv` は const 呼び出しできる全長線形積。形・重み・定数項・乗算結果の長さが不正なら `std::invalid_argument`、$n>\texttt{INT_MAX}/4$ は `std::length_error`、標数条件違反は `std::domain_error`。

```cpp
#include "fast/fps/EulerProduct.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>

int main() {
    using F=eez::daily::ntt998::mint;
    using V=std::vector<F>;
    const auto conv=[](const V& x,const V& y){
        return eez::daily::ntt998::convolution(x,y);
    };
    using P=eez::fast::EulerProduct<F,decltype(conv)>;
    P p(4, { {1,2,F(1)}, {2,1,F(1)} },conv);
    assert((p.coefficients()==V{1,1,2,1,1}));
    auto r=p.pullback({0,0,0,0,1});
    assert(r[0].usage==F(2) && r[1].usage==F(1));
}
```

## 原理

$S_i=(1-x^{w_i(c_i+1)})/(1-x^{w_i})$ なので、分母の指数に $a_i$、カットオフの分子には $-a_i$ を加える。カットオフが打ち切り範囲外であれば先に除外するため、`cap+1` のオーバーフローを起こさない。まとめた指数 $e_d$ から対数微分 $$H=xG'/G$$ を倍数への篩で求める。定数項は 1 とし、Newton 倍化で $$H G-xG'$$ の高次残差を逆級数で割り、次数で割ってから $G$ を掛け戻して修正する。

逆変換は $H$ を計算後、約数和 $H_d=\sum_{j\mid d}j e_j$ を低次順に引き去り、$d$ で割る。この三角構造と $n!$ の可逆性が一意性を保証する。感度では報酬を反転した線形畳み込みで全ての $\langle\mathrm{reward},Gx^j\rangle$ を求める。ログの係数では倍数の項を $j$ で割って加算し、選択数のマークでは指数微分の $j$ が除数を打ち消す。分子側のカットオフではマーク変数による微分に $c_i+1$ が掛かる。

## 計算量

$M(n)$ は畳み込み時間、$m$ は因子数です。$M(n)/n$ が非減少とします。

- 構築・感度：$O(M(n)+n\log n+m)$。
- 逆変換：$O(M(n)+n\log n)$。
- 領域：$O(n+m)$ に加え、畳み込みが使う作業領域。

## 検証・計測

独立 2,200 例で有限・無制限因子、指数感度と選択数、逆変換を検証。Library Checker は Partition Function 11 件・#P Subset Sum 24 件の通常の係数だけをローカルで照合した。オンライン提出はしていない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 シード中央値。次数 60,000・小重み 10,000 因子は構築 0.116 秒、独立なスライド DP 0.733 秒、感度 0.0226 秒（ピーク約 4.9 MiB）。広い重み 2,000 因子・次数 50,000 は構築 0.113 秒 対 DP 0.0962 秒、単一因子・次数 100,000 は 0.179 秒 対 0.000110 秒。少数・疎な因子では専用法が速い。
