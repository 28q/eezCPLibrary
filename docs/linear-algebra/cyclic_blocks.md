---
title: 行列の巡回ブロック分解と累乗
documentation_of: ../../fast/linear-algebra/CyclicBlocks.hpp
---

体上の固定正方行列を、不変な巡回部分空間の直和へ決定的に分解する。多項式の因数分解、乱数、体の大きさの仮定は不要。分解を保存して、異なる指数の行列累乗やベクトルへの適用に再利用できる。

## API

- `eez::fast::CyclicBlocks<F>(Matrix a)`：行優先の正方行列（`Matrix = std::vector<Vector>`、`Vector = std::vector<F>`）。空行列も可。非正方なら `std::invalid_argument`、サイズが `INT_MAX/4` を超えれば `std::length_error`。後者は表現限界であって実用上限ではない。
- `basis()` と `inverse_basis()`：列に新基底を並べた行列 $S$ とその逆行列への const 参照。$S^{-1}AS$ はブロック対角で、各ブロックは下副対角に 1、最後の列に多項式の非最高次係数の符号反転を置く companion matrix。
- `blocks()`：ブロックごとのモニック多項式への const 参照。各行の係数は低次順。整除順は保証しないので、不変因子の列としては扱えない。
- `minimal_polynomial()`：最小多項式（各ブロック多項式のモニックな最小公倍多項式）。空行列では定数 1。
- `power(std::uint64_t k)`：$A^k$。 `apply(std::uint64_t k, const Vector& v)`：$A^kv$。長さが違うベクトルは `std::invalid_argument`。0 乗は恒等、`UINT64_MAX` まで使える。

`F` は正確な体の型で、0・1 の構築、加減乗算・等値比較、0 でない元の `.inv()` が必要。浮動小数点の近似判定や零因子のある剰余環には使えない。演算の中間値も呼び出し側の型で正確に表すこと。

体演算で、前処理は最悪 $O(n^4)$（種の取り直しなしなら $O(n^3)$）、領域 $O(n^2)$。分解後は `apply` が $O(n^2(1+\log(k+1)))$、`power` が $O(n^3+n^2\log(k+1))$。各ブロックで $x^k$ を多項式で割った余りを二乗法で求め、元の基底へ戻す。

```cpp
#include "fast/linear-algebra/CyclicBlocks.hpp"
#include <cassert>

struct Bit {
    int v;
    Bit(int n) : v(n & 1) {}
    Bit operator+(Bit b) const { return v ^ b.v; }
    Bit operator-(Bit b) const { return *this + b; }
    Bit operator*(Bit b) const { return v & b.v; }
    bool operator==(Bit b) const { return v == b.v; }
    Bit inv() const { assert(v); return *this; }
};

int main() {
    using Plan = eez::fast::CyclicBlocks<Bit>;
    Plan p(Plan::Matrix{ {0, 1}, {1, 1} });
    assert((p.minimal_polynomial() == Plan::Vector{1,1,1}));
    assert((p.apply(3, {1,0}) == Plan::Vector{1,0}));
}
```

## 原理

種 $v$ から $W=(v,Av,\ldots,A^{d-1}v)$ を並べ、最初の一次従属でモニックな消去多項式 $f$ を得る。独立な $d$ 行 $P$ を選び、$uW=(0,\ldots,0,1)$ となる、$P$ に台を持つ行 $u$ を作る。$K$ の行を $u,uA,\ldots,uA^{d-1}$ とすると $KW$ は反対角が 1、反対角の手前が 0 で可逆。$\ker K$ が $A$ 不変であることと $u f(A)=0$ は同値。前者なら $uA^d$ は $K$ の行空間に属し、独立な $KW$ 上で比較するとその係数は $-f$ の低次係数に固定される。逆向きは $K$ の各行を右から $A$ 倍して確認できる。

条件を満たせば $I-W(KW)^{-1}K$ で補空間に射影する。非ピボット行を $N$ とすると商空間の座標は $y_N-W_NW_P^{-1}y_P$ で、その上で同じ手順を繰り返せる。満たさなければ $u f(A)e_j\ne0$ となる座標 $j$ を選ぶ。その軌道の多項式 $g$ は $f$ を割り切らない。$h=g/\gcd(f,g)$ として、$h$ と共通の因子を反復 gcd で $g$ から全て除く。除いた側の完全な素因子冪を第 2 の軌道から、残りを第 1 の軌道から取り出すと、互いに素な消去多項式の積が $\operatorname{lcm}(f,g)$。二成分の和を次の種にすると次数が真に増える。個々の因子を求める必要はない。

作業中の残り次元を $m$、軌道次数を $d$ とすると、軌道・双対・補空間の計算は主に $O(n^2d)$。接頭辞の失敗で使う追加軌道の次数も、次の消去多項式の次数以下。再試行の次数は狭義増加し、抽出したブロック次数の和は $n$ なので、最悪で全体 $O(n^4)$、成功のみなら $O(n^3)$。既出の倍乗を保存する実装ではない。

## 検証・計測

Library Checker の Pow of Matrix を公式データ 43 件でローカル照合（行列の累乗のみ）。体・基底・最小性・ベクトルへの適用は 7,610 ケースの独立照合などで確認。オンライン提出ではない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 シード中央値。法 998244353 の密行列 $n=200$ では前処理 47 ms、累乗行列 8 個が 0.378 s。通常の二乗法で 63 個の二乗行列を先に作ると前処理 0.838 s、同じ 8 個を 2.81 s。逆に前処理済みのベクトル適用 20 回は 0.510 s 対 0.187 s で、二乗行列を保存する方法が速い。$n=128$ の対角行列のベクトル 20 回も 4.30 ms 対、成分ごとの専用法 0.521 ms。上副対角の冪零 Jordan 行列 $n=200$ は種の次数が 1 ずつ伸びる例で、前処理だけで 2.60 s（専用のシフトなら前処理不要）。小さい指数だけなら、元の行列を直接使う方が軽い。
