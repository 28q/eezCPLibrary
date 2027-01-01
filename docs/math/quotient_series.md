---
title: 商集合上のディリクレ畳み込み・逆元・冪・対数・指数（対数 NTT）
documentation_of: ../../fast/math/QuotientSeries.hpp
---

## 問題

整数 $1\le N<2^{42}$ と、異なる正の商 $x=\lfloor N/d\rfloor$ ごとの累積和 $F(x)=\sum_{i\le x}f(i)$ が与えられる。
ディリクレ積 $H(x)=\sum_{ij\le x}f(i)g(j)$、除算、形式的な冪や指数などを同じ商すべてについて求める。

入力も出力も商の昇順に並ぶ累積和表。先頭は $f(1)$、末尾は $F(N)$。積の単位元 $\delta$ は係数では $\delta(1)=1$、$\delta(i>1)=0$ なので、表では全要素が 1 になる。

## 使用例

$\zeta$ の係数をすべて 1 とすれば、$\zeta^2$ の係数は約数の個数、$\zeta^{-1}$ の係数はメビウス関数になる。

```cpp
#include "fast/math/QuotientSeries.hpp"
#include <cassert>

int main() {
    eez::fast::QuotientSeries998 q(10);
    auto zeta = q.zero();
    for (int i = 0; i < q.size(); ++i) zeta[i] = q.point(i);
    auto tau = q.square(zeta);
    assert(tau.back() == 27);
    assert(q.inverse(zeta).back() == -1);
    assert(q.solve_left(zeta, tau) == zeta);
    assert(q.exp(q.log(zeta)) == zeta);
    assert(q.pow(zeta, 3) == q.product(tau, zeta));
}
```

## 実装の選択

- `eez::fast::QuotientSeries<T> q(N)` は [双曲線法](https://28q.github.io/eezCPLibrary/fast/math/QuotientAlgebra.hpp.html) を使う。小さな $N$ や一般の環向け。
- `eez::fast::QuotientSeries998 q(N)` は法 998244353 の対数 NTT 版。係数は `eez::daily::ntt998::mint`。
- `fast/math/QuotientSeriesAvx2.hpp` を include すると `eez::fast::QuotientSeriesAvx2 q(N)` を使える。係数は `eez::ntt998::mint`。GCC で `-O3 -mavx2 -mbmi -mbmi2 -mpopcnt -mlzcnt` を指定し、対応 CPU で実行する。
- `QuotientSeries<T, Conv> q(N, conv, limit)` では通常の多項式の線形畳み込みを指定できる。定数オブジェクトとして呼べる `conv(a,b)` は積順を保ち、長さ $|a|+|b|-1$ の vector を返すこと。`limit` は畳み込みの出力長の上限（64 以上、既定 $2^{23}$）。小さくすると丸め誤差の補正が増える。

## API

以下の積・冪はすべてディリクレ積。表は `std::vector<T>` で、`size()`、`point(i)`、`index(x)` は QuotientAlgebra と共通。`degree()` は $D=\lfloor\log_2 N\rfloor$ を返す。

| 呼び出し | 結果・条件 |
| --- | --- |
| `zero(), one()` | 零元、単位元 $\delta$ |
| `product(f,g), square(f)` | $f*g, f*f$ |
| `solve_left(f,h), solve_right(f,h)` | それぞれ $f*g=h, g*f=h$ を解いて $g$ を返す |
| `inverse(f)` | $f^{-1}$。除算と逆元は最後の引数に $f(1)$ の両側逆元を明示してもよい |
| `pow(f,k)` | 64 bit までの整数冪。0 乗は単位元、負の冪には逆元が必要 |
| `geometric_sum(f,k)` | $\sum_{0\le j<k}f^j$。$k$ は非負の uint64、除算不要 |
| `compose(c,f)` | 通常の係数列 $c$ を定数項から渡し、$\sum c_j f^j$ を計算。$f(1)=0$、係数を左から掛ける |
| `log(f)` | $f(1)=1$ で $\log f$ |
| `exp(f), sin(f), cos(f)` | $f(1)=0$ でそれぞれの Taylor 展開 |
| `pow_unit(f,a)` | $f(1)=1$ で一般化二項展開による $f^a$。$a$ は他の係数と可換 |
| `sqrt(f), root(f,k)` | $f(1)=1$ で先頭係数が 1 の平方根・$k$ 乗根。$2,k$ はそれぞれ可逆 |

除算・逆元の逆係数を省略すると `f[0].inv()` を使う。積・左右の除算・合成は非可換環にも対応する。Taylor 展開と二項展開では $1,\ldots,D$ が可逆で `T(i).inv()` が使えること。長さや先頭係数の条件違反、明示した逆係数の誤りは `std::invalid_argument`。自動で反転する先頭係数や根の次数が 0 なら `std::domain_error`。

## アルゴリズム

$M=\lfloor\sqrt N\rfloor$, $H=\lfloor N/(M+1)\rfloor$ とする。$1$ から $M$ の係数は累積和の差分で得る。まずこの範囲で約数篩を行う。除算の場合も、未知の $g(1),\ldots,g(M)$ はここで確定する。

大きい商 $x=\lfloor N/d\rfloor$ に対して、$i,j\le M$ かつ $ijd\le N$ の項をまとめて求める。$s$ を対数の倍率として、$s\log_2 i$ を上側へ丸めた位置に係数を加え、線形畳み込み後に累積和を取る。$s\log_2(N/d)$ の下界までを採用すれば余分な項は入らない。

`log_lower` は仮数を固定小数点 Q63 で正規化し、32 回の二乗で対数の小数部を取り出す。各切り捨ての対数誤差は $2^{-62}$ 未満で、元の対数に換算すると幾何級数で抑えられる。返り値は $2^{32}\log_2 i$ の下界で誤差は 2 未満。この誤差も含め、取りこぼす組は
$\log_2(N/(ijd))<(2+8s/2^{32})/s$ を満たす。$s\le M<2^{21}$ より $N-ijd<1.4N/s$。
そこでこの短区間を区間篩で素因数分解し、素因数の指数を 3 つの添字に割り振る。等しい部分積の対称性を省き、最後に添字の順序を復元して、取りこぼした項だけを足す。

$i,j$ の双方が $M$ を超える項はない。一方だけが超える項には
$\sum_{i\le H/d} f(i)(G(\lfloor N/(id)\rfloor)-G(M))$
と左右を入れ替えた和を使う。除算では $i=1$ の未知項を分離すると、残りは小さい商から決まる。したがって逆元・左右の除算も線形畳み込みは 1 回で足りる。

$f(1)=0$ のときは $f^j$ の最初の非零係数が現れ得る添字は $2^j$ 以上なので $f^{D+1}=0$。合成は $D$ 次で打ち切り、約 $\sqrt{D+1}$ 項ずつに分けてブロック単位で Horner 法を使う。対数や指数にも同じ合成を使う。

## 計算量

積・除算・逆元 1 回の時間を $P$ とする。

- 双曲線法は $P=O(N^{3/4})$、空間 $O(M)$。
- 対数 NTT は $P=O((s+N/s)\log^2 N)$、空間 $O(M\log N)$。$s=\min(M,\lfloor(\lfloor\mathrm{limit}/2\rfloor-2)/(1+\lfloor\log_2 M\rfloor)\rfloor)$。$s=\Theta(M)$ なら $P=O(\sqrt N\log^2 N)$。補正の列挙数は [Shiu の評価（補題 12）](https://arxiv.org/pdf/1805.05123) を三重約数関数に適用すると $O((N/s)\log^2 N)$。
- 整数冪・等比和は $O(P\log(2+|k|))$ 時間。合成・対数・指数・三角関数・二項展開・根は $O(P\sqrt{D+1}+M(D+1))$ 時間、積の作業領域に加えて $O(M\sqrt{D+1})$ 空間。

## 検証

`tests/quotient_series.cpp` は双曲線法との全商比較、平方数と $M(M+1)$ の前後、短い NTT 上限、非可換な 2 次行列の左右除算、合成の逐次評価、指数と対数の往復などを検証する。
