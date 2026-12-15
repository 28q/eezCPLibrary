---
title: 直積巡回群の畳み込みと線形方程式
documentation_of: ../../fast/convolution/Torus.hpp
---

有限体上のトーラス（巡回群の直積）上で、巡回畳み込み、繰り返し作用の累乗、逆問題を同じ DFT で処理する。各軸で端をまたいで加算する。通常のゼロ詰め線形畳み込みとは異なる。

## API

- `eez::fast::Torus(std::uint32_t p, const std::vector<int>& dims)`：$2\le p\le\texttt{INT_MAX}$ の素数、全ての軸長 $d_i\ge1$ は $p-1$ の約数、セル数 $N=\prod_i d_i\le2^{20}$。軸 0 が最も速く変化（位置 $x_0+d_0(x_1+d_1(\ldots))$）。空軸列・全軸 1 は 1 セル。
- `Vec = std::vector<std::uint32_t>` は $N$ 個の正規化済み剰余 $[0,p)$。素数・軸長・配列長・値域の違反には `std::invalid_argument`、容積超過は `std::length_error`。
- `forward(a)`、`inverse(a)`：正指数を順変換とする相互逆変換。軸 $d$ の根は $g^{(p-1)/d}$、$g$ は最小の正の原始元（$p=2$ では 1）。逆変換は指数の符号を反転し、全体を $N^{-1}$ 倍。
- `multiply(a,b)`：群の座標ごとの加算について $c_x=\sum_y a_y b_{x-y}$。
- `power(kernel,k)`：畳み込み $k$ 乗、$k$ は `std::uint64_t`、0 乗は原点に 1 の単位元。
- `solve(kernel,rhs)`：`kernel * x = rhs` を解く。 `Solution{rank,obstruction,values}`。 `rank` は作用の階数。可解なら `obstruction == -1` かつ自由な周波数を 0 に固定した特解。不可解なら `values` は空で、`obstruction` は `forward(kernel)[j]==0` かつ `forward(rhs)[j]!=0` となる最初の周波数の平坦化 ID。

```cpp
#include "fast/convolution/Torus.hpp"
#include <cassert>

int main() {
    eez::fast::Torus t(5, {2});
    assert((t.multiply({1,2}, {3,4}) == eez::fast::Torus::Vec{1,0}));
    auto z = t.solve({1,4}, {2,3});
    assert(z.rank == 1 && z.obstruction == -1);
    assert((t.multiply({1,4}, z.values) == eez::fast::Torus::Vec{2,3}));
    auto b = t.solve({1,4}, {1,0});
    assert(b.rank == 1 && b.obstruction == 0 && b.values.empty());
}
```

## 原理と計算量

試し割りで素数性と $p-1$ の相異なる素因数を求め、候補を昇順に調べる。各素因数 $q$ に対し $g^{(p-1)/q}\ne1$ のときに限り位数が $p-1$。試し割りは $O(\sqrt p)$、調べた原始元候補 1 個につき最大 $O(\omega(p-1)\log p)$ 回の剰余演算。軸ごとの DFT を各直線に適用すると全群の DFT になり、畳み込みが成分ごとの積に対角化される。非零スペクトルの個数が階数であり、零スペクトル位置だけが自由変数・整合条件になる。

2 冪の軸はビット反転と radix-2 DIT、残る長さ 64 以下の軸は直接 DFT、それより長い軸は Bluestein 法。整数の二項式で $ij=\binom i2+\binom{j+1}2-\binom{j-i+1}2$ と分離するので、偶数長でも原始根の平方根や「半分の指数」への除算は不要。前後の chirp を掛け、畳み込みは長さの 2 倍程度に詰めて 3 素数の NTT で求める。各出力係数の整数和は高々 $2^{20}(p-1)^2<PQR$（$P=998244353,Q=1004535809,R=469762049$）。従って 3 剰余から一意に復元して法 $p$ に還元できる。

1 回の変換時間は $O(N(1+\sum_i c_i))$。長さ 1 を除き、2 冪または Bluestein の軸は $c_i=\log d_i$、直接 DFT の軸は $c_i=d_i$。軸の表作成は直接の場合 $O(d_i^2)$、Bluestein では $O(d_i\log d_i)$、2 冪なら $O(d_i+\log d_i\log p)$（他に軸根の計算）。表・作業領域は合わせて $O(N)$（直接用の表は $d_i\le64$）。 `multiply` は変換 3 回、`power` は変換 2 回＋ $O(N\log(k+1))$、`solve` は最大 3 回＋ $O(N\log p)$。

## 検証・計測

Library Checker の Multivariate Convolution Cyclic を公式 24 ケースでローカル照合（積のみ）。変換・累乗・階数・特解・不整合の周波数は、直接和・連立方程式・閉形式などで独立に確認。オンライン提出はしていない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 シード中央値。998244353 の形 (119,7) で 8 積が約 9.21 ms（前処理 1.08 ms）対、直接和 77.1 ms。形 (7,17,1024) の 2 積は 28.6 ms、全軸を従来の経路で処理すると 422 ms。2 冪の 65,536 要素で 3 積は約 15.4 ms、比較した専用の 998244353 巡回 NTT は 32.7 ms（特定環境・実装の比較）。一方、6 要素で 2,000 セットの構築＋積は 1.35 ms 対直接和 0.95 ms。長さ 69,632 で片方の非零が 4 個だけなら 3 積で約 0.95 s、疎な直接和は約 0.011 s。大規模の密な一般形状については出力係数の標本を直接照合した。
