---
title: 商集合上の Dirichlet 畳み込み・除算と累積和
documentation_of: ../../fast/math/QuotientAlgebra.hpp
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 整数 N と、異なる商 x=⌊N/d⌋ ごとの F(x)=Σ(i≤x) f(i)、G(x)=Σ(i≤x) g(i) が与えられます。

### 求めるもの

- 同じ商 x ごとに、Σ(ab≤x) f(a)g(b) を返します。入力表の同じ位置を掛けるだけではありません。

## 制約（適用条件）

- 1 ≤ N < 2^42。入力の順序は商の昇順です。
- 非可換でも積順を保ちます。除算・逆元には先頭係数の両側逆元が必要です。

対数 NTT による積・左右の除算・逆元と、冪・対数・指数・合成は [商集合上のディリクレ級数](https://28q.github.io/eezCPLibrary/fast/math/QuotientSeries.hpp.html) を参照。入力表の形式は共通です。

## API

`eez::fast::QuotientAlgebra<T> q(N)`。 `size()` は商の種類数、`point(i)` は昇順で 0 始まりの商、`index(x)` は存在する商の厳密な逆で、前後の商に丸めない。`size()`、`point(i)`、`index(x)` は定数時間。`product(f,g)` は $f*g$ の累積和表。入力は `std::vector<T>` で、位置 $i$ には `q.point(i)` 以下の元の係数の和を入れる。要素ごとの積ではない。

- `solve_left(f,h,unit)`：$f*g=h$ を満たす $g$。
- `solve_right(f,h,unit)`：$g*f=h$ を満たす $g$。
- `inverse(f,unit)`：Dirichlet 逆元の累積和表。Dirichlet の単位元の表は全位置が1（係数では最初だけが1）。`unit` は渡した因子の先頭係数 $f(1)$ の両側逆元でなければならない。

`T` は 0,1、加減算、順序付き積、等値比較を備える環の型。乗法は非可換でもよい。次元や逆元が不正、または $N=0$ は `std::invalid_argument`、範囲外の商・添字は `std::out_of_range`、$N\ge2^{42}$ は `std::length_error`。中間値のオーバーフローは呼び出し側の型で防ぐ。

```cpp
#include "fast/math/QuotientAlgebra.hpp"
#include <cassert>
#include <vector>
int main() {
    eez::fast::QuotientAlgebra<long long> q(6);
    std::vector<long long> one;
    for(int i=0;i<q.size();++i)one.push_back(q.point(i));
    auto divisors=q.product(one,one);
    assert(divisors.back()==14);
    assert(q.solve_left(one,divisors,1)==one);
}
```

## アルゴリズム

商集合は正の整数で割って床を取る操作で閉じる。小さい点は係数の差分から通常の約数篩。残りは各点 $x$ で $r=\lfloor\sqrt x\rfloor$ として、積が $x$ 以下の組を左または右の添字が $r$ 以下の 2 群へ分け、共通の $r\times r$ 長方形を 1 回引く。左右で係数の積順は変えない。除算では未知の累積和に掛かる先頭係数の項を分離し、残りは既知の小さい点だけで計算して適切な側から逆元を掛ける。

大きい点の処理量は $\sum_{d\le\sqrt N} O(\sqrt{N/d})$。小さい商を求める際、切り上げた 64 ビット逆数との積を使う。$x i<2^{63}$ の範囲では誤差が $1/i$ 未満で床を変えない。

## 計算量

- 構築・格納：$O(\sqrt N)$。
- 積・左右の除算・逆元：$O(N^{3/4})$ 時間、$O(\sqrt N)$ 空間。

整数の比較や環演算は定数時間として数えます。

## 検証・計測

独立 1,836 例と 300,000 境界チェック。Library Checker の Dirichlet Convolution and Prefix Sums 24 件・Inverse and Prefix Sums 25 件はローカルで検証した。公式ケースは法 998244353 のスカラーに限る。各ケース 30 秒枠のローカル単独計測では積 9.810 秒・約 40 MiB、逆元 8.828 秒で、環境によっては問題の実行時間制限に近い。オンライン提出はしていない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 シード中央値。$N=10^8$ の 19,999 全点で積 10.8 ms 対単純な商の区間分割 43.8 ms。$N=10^{10}$ の 199,999 点で積 0.317 秒、左右の除算 0.314 / 0.329 秒、ピーク約 8.4 MiB（積を 128 点で独立照合、左右の復元は全点）。片方が Dirichlet 単位元と分かるなら単に入力をコピーする方が圧倒的に速い（$N=10^9$ で 2 回、0.267 ms 対汎用積 110 ms）。
