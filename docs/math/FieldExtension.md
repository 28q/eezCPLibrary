---
title: 体拡大の統一 API・平方根・k 乗根・代数拡大と有限体
documentation_of: ../../daily/math/FieldExtension.hpp
---

<!-- eez:problem-statement -->

## 問題

基礎体と追加する根・多項式が与えられる。対応する拡大や商環で四則演算を行い、指定した有限体では平方根・$k$ 乗根を求める。例えば有理数に $\sqrt[3]{2}$ を加えた体で正確に計算できる。C++20 の `#include "daily/math/FieldExtension.hpp"` と `eez::daily` で利用できる。有限体部分には GCC・Clang の 128 ビット整数が必要。

| 指定する入力・演算 | 最初に書くコード | 元の型 |
|---|---|---|
| 既約性を仮定せず $T^k=a$ を追加 | `auto A = AlgebraicExtension<F>::radical(k,a);` | `vector<F>` |
| 実行時のモニック多項式 $f$ で割る | `AlgebraicExtension<F> A(f);` | `vector<F>` |
| 定数の根を追加し四則演算子を使う | `using T = RadicalExtension<F,3,2>;` | `T`、$T^3=2$ の基底で保存 |
| 二次拡大 $a+b\sqrt D$ を高速に扱う | `using Q = QuadraticExtension<F,D>;` | `Q` |
| 素体で根や位数を求める | `auto K = prime_field<F>();` | `F` |
| 二次拡大体の中で根を探す | `auto K = quadratic_field<F,D>();` | `Q` |
| 既約多項式を指定した有限体 | `auto K = finite_field<F>({-3,0,1});` | `vector<F>`。例は `F=ModInt<7>` |
| 次数だけ指定して既約多項式を自動生成 | `auto K = finite_field_of_degree<F>(n);` | `vector<F>` |
| $\mathbb F_{2^n}$ のビット演算 | `auto K = binary_field(8,0x1b);` | `uint64_t`。最高次の 1 は省略 |

## 制約（適用条件）

上の 3 行は有理数体や既存の拡大体など、正確な四則演算・等値判定・0 と 1 の構築ができる体を係数に取る。有限体のファクトリで使う `F` は `ModInt<P>` などの静的な素体型。多項式の係数はすべて定数項から昇順。

## 使用例

~~~cpp
#include "daily/math/FieldExtension.hpp"
#include "daily/math/Rational64.hpp"
#include <cassert>
using namespace eez::daily;

int main() {
    using F = ModInt<998244353>;
    using Q = QuadraticExtension<F, 3>;
    auto K = quadratic_field<F, 3>();
    Q r = sqrt_ext<3>(F(5));
    assert(r.square() == Q(5));
    assert(sqrt(Q(3, 2).square()).value().square() == Q(3, 2).square());
    // X=12=2^2*3. Each occurrence contributes its fixed square root.
    auto a = sqrt_ext<3>(F(2)), b = sqrt_ext<3>(F(3));
    assert((a*a*b) * b == Q(6));
    assert(K.positive_power_sum(Q(1), 100) == Q(100));

    auto L = finite_field<ModInt<7>>({-3, 0, 1});
    auto x = L.add(L.one(), L.generator());
    auto roots = L.kth_roots(L.pow(x, 12), 12).value();
    assert(roots.count == 12);
    for (auto y : L.list_roots(roots, 12)) assert(L.pow(y,12) == L.pow(x,12));
    auto B = normal_basis(L);
    assert(B.expand(B.coordinates(x)) == x);

    using R = Rational64;
    assert(rational_kth_root(R(-8,27), 3) == R(-2,3));
    using C = RadicalExtension<R, 3, 2>;
    auto t = C::generator();
    assert((1+t) * (1-t+t*t) == 3);
    auto A = AlgebraicExtension<R>::radical(3, R(2,5));
    assert(A.pow(A.generator(), 3) == A.constant(R(2,5)));
    auto H = binary_field(8, 0x1b);
    assert(H.square(H.sqrt(37).value()) == 37);
}
~~~

## API

### 平方根と k 乗根

`sqrt_ext` は基礎体から二次拡大体に根を持ち上げる。`K.kth_root` は指定した体の中で根を探す。存在しない場合も記号として計算を続けたいときは `radical(k,a)` の `generator()` を使う。$T^k-a$ が可約なら追加後は零因子を持つ商環になる。

| API | 戻り値と条件 |
|---|---|
| `sqrt_ext<D>(x)` | 奇素数の素体の元 `x` を受け取り、`QuadraticExtension<F,D>` の平方根を必ず 1 個返す。`D` は非平方元に限る |
| `rational_kth_root(x,k)` | `Rational64` の分子・分母を整数演算で判定。負数の奇数乗根にも対応し、有理数で表せなければ `nullopt` |
| `prime_scalar_sqrt(x)` | 素体内の平方根 1 個、なければ `nullopt` |
| `sqrt(z)` / `quadratic_sqrt(z)` | `z=a+b√D` 自身の平方根を `optional<Q>` で返す。素体・有理数体・それらの二次拡大を重ねた塔に対応 |
| `try_sqrt_extension<F,D>(x,fn)` | `fn(F) -> optional<F>` を指定して係数を持ち上げる。標数は 2 以外、`D != 0` |
| `quadratic_sqrt(z,fn)` | 同じ条件で任意の係数体上の二次拡大に対応 |
| `K.is_square(x)` / `K.quadratic_character(x)` | 平方判定と指標。0 は指標 0、標数 2 の非零元はすべて 1 |
| `K.sqrt(x)` | 標数 2 は逆 Frobenius、奇標数は Tonelli–Shanks。`optional<E>` |
| `K.is_kth_power(x,k)` / `K.root_count(x,k)` | 存在判定と個数。`k` は正の 64 ビット符号なし整数 |
| `K.kth_root(x,k)` | $y^k=x$ となる `y` を 1 個返す。解なしは `nullopt` |
| `K.kth_roots(x,k)` | `optional<RootSet>`。全解を `first * ratio^i`、`0 <= i < count` で保持。0 の根は 0 だけ |
| `K.root_at(roots,i)` | 0 始まりの i 番目。数値の昇順は保証しない |
| `K.list_roots(roots,limit)` | 全解を列挙する。個数が上限を超えると `length_error` |
| `K.root_of_unity(n)` | 位数がちょうど n の元。n は乗法群の位数の正の約数 |
| `K.polynomial_roots(f)` | 体内にある相異なる根をすべて返す。係数も拡大体の元。零多項式は `invalid_argument` |
| `K.solve_quadratic(a,b,c)` | $aX^2+bX+c=0$ の相異なる根。標数 2、一次式、重根にも対応 |
| `K.polynomial_from_roots(v)` | 指定した根を重複込みで持つモニック多項式 |

**XOR 畳み込みの注意点**　積 $X=d^2u$（$u$ は平方因子を持たない）から $du$ を求めるとき、各素数について一度だけ `r[j] = sqrt_ext<3>(F(p[j]))` を決める（`F=ModInt<998244353>`）。各出現ごとに `r[j]` を掛け、出現回数が奇数の素数には最後に同じ `r[j]` をもう 1 回掛ける。合成数ごとに独立に平方根を選ぶと符号が一致しないことがある。FWT 後の $x+\cdots+x^n$ は `K.positive_power_sum(x,n)` で計算できる。

### 共通の算術

`A` と `K` のどちらにも使える。`E` は各コンテキストの要素型。異なる法・基底の元は同じ型でも混ぜない。

| API | 内容 |
|---|---|
| `degree()` / `zero()` / `one()` / `constant(a)` | 次数、0、1、基礎体からの埋め込み。二元体では定数の下位 1 ビット |
| `add(x,y)` / `sub(x,y)` / `neg(x)` | 加算、減算、符号反転 |
| `mul(x,y)` / `square(x)` | 乗算、二乗 |
| `try_inverse(x)` / `inverse(x)` / `divide(x,y)` | 逆元がなければ順に `nullopt`、例外、例外 |
| `batch_inverse(v)` | 逆元計算 1 回で一括反転。非単元を含めば `nullopt` |
| `pow(x,n)` / `pow_signed(x,n)` | 符号なし・符号付き 64 ビット累乗。負指数では単元が必要 |
| `is_zero(x)` / `is_one(x)` | 0 と 1 の判定 |
| `powers(x,n)` | $1,x,\ldots,x^{n-1}$ を並べる |
| `pow_sum(x,n)` | $x^n$ と $\sum_{i=0}^{n-1}x^i$ の組。除算不要 |
| `geometric_sum(x,n)` / `positive_power_sum(x,n)` | $0$ 乗から $n-1$ 乗、または $1$ 乗から $n$ 乗の和。`n=0` はともに 0 |
| `horner(c,x)` | 拡大体の元を係数とする多項式を評価 |
| `context()` | 基礎となる演算オブジェクトへの定数参照 |

### 有限体の API

`K` の位数は $q=p^n\le 2^{64}$。`K.at(i)` は基底の係数を p 進数で指定する。例えば二次拡大で `at(p)` は生成元、`constant(p)` は 0 になる。

| API | 内容 |
|---|---|
| `characteristic()` / `cardinality()` / `group_order()` | $p,q,q-1$。`cardinality()` のみ 128 ビット |
| `index(x)` / `at(i)` / `random(rng)` | 元と整数の相互変換、一様乱択 |
| `multiplicative_order(x)` / `is_primitive(x)` / `primitive_element()` | 非零元の位数、乗法群生成元の判定と取得 |
| `frobenius(x,s=1)` / `inverse_frobenius(x,s=1)` | $p^s$ 乗とその逆写像 |
| `in_subfield(x,s)` | $\mathbb F_{p^s}$ に属するか。以下、部分体の次数 s は n の正の約数 |
| `conjugates(x,s=1)` / `element_degree(x)` | 部分体上の相異なる共役の列、素体上の次数 |
| `trace(x)` / `norm(x)` | 素体へのトレース、ノルム。戻り値は拡大体の型 `E` |
| `relative_trace(x,s)` / `relative_norm(x,s)` | 部分体への相対トレース、相対ノルム。共役の重複も数える |
| `minimal_polynomial(x,s=1)` | 部分体上の最小多項式。係数は `E` |
| `characteristic_polynomial(x,s=1)` | 部分体上の乗算写像の特性多項式。最小多項式の適切な冪 |

次は `finite_field` または `finite_field_of_degree` の戻り値で利用する。

| API | 内容 |
|---|---|
| `field_embedding(K,L)` | 同じ素体上で生成元の像を自動探索。次数が割り切れなければ `nullopt`。同次数なら同型 |
| `map.apply(x)` / `map.preimage_plan()` | 埋め込みと逆像の前計算。`plan.preimage(y)` で像の外なら `nullopt` |
| `linearized_plan(K,c)` | $\sum c_i X^{p^i}=b$ の左辺を線形写像として前計算。`solve(b)` で整合性と特解、`right_kernel()` で核の基底 |
| `artin_schreier(K,b)` | $X^p-X=b$ の特解または `nullopt` |
| `is_normal(K,x)` / `normal_basis(K)` | 共役が基底をなすかの判定、正規基底の生成 |
| `ExtensionBasis<F> B(columns)` | 列ベクトルを並べて任意の基底を構築。一次従属なら例外 |
| `B.vectors()` / `B.coordinates(x)` / `B.expand(v)` | 基底の取得、基底への分解、元の復元 |
| `B.dual(A)` | 同じ法の `AlgebraicExtension<F>` を指定してトレース双対基底を取得。退化すれば `nullopt` |

### 任意の係数体と商環の API

`A` の係数型を `F`、次数を n とする。`A.reduce` 以外で受け取る元の長さは n。`A.trace` などは `K` と異なり基礎体の係数型に戻す。

| API | 内容 |
|---|---|
| `A.modulus()` / `A.generator()` / `A.basis(i)` | 法、$T$ の剰余類、$T^i$ |
| `A.reduce(c)` / `A.as_base(x)` | 任意長の係数列を簡約、定数なら基礎体へ射影 |
| `A.scale(x,c)` / `A.evaluate(c,x)` | 基礎体のスカラー倍と基礎体係数多項式の評価 |
| `A.try_divide(x,y)` / `A.solve_mul(y,x)` | 前者は y が単元のときだけ除算。後者は零因子でも $yz=x$ の特解を探す |
| `A.multiplication_matrix(x)` | $v\mapsto xv$ の行列表現。行を並べた形式 |
| `A.coordinates(cols,x)` / `A.power_coordinates(a,x)` | 指定列の線形結合、または $1,a,\ldots,a^{n-1}$ で表現。不能なら `nullopt` |
| `A.trace(x)` / `A.norm(x)` / `A.trace_pair(x,y)` | 乗算行列のトレース、行列式、積のトレース |
| `A.minimal_polynomial(x)` / `A.characteristic_polynomial(x)` | べき列の最初の従属関係と、乗算行列の特性多項式。可約な法にも対応 |
| `A.generates(x)` / `A.is_embedding_image(S,y)` | 代数全体の生成判定、S の生成元を y に送る準同型が単射か |
| `RadicalExtension<F,N,D>` | `generator()`、`c[i]`、`coefficients()`、`context()`、四則・複合代入、`square`、`pow`、`try_inverse`、`trace`、`norm`、最小・特性多項式。整数 D は符号付き 64 ビット |

二次拡大を重ねる場合や有理数を使う場合は基礎体の演算自体が正確であることが必要。`Rational64` の分子・分母が表現範囲を超えれば例外となる。

## アルゴリズムと計算量

- 次数 n の商環の積・逆元・乗算行列は基礎体演算で $O(n^2)$。最小・特性多項式は巡回部分空間を順に足し、各ブロックの最初の従属関係を掛け合わせる。時間 $O(n^3)$、空間 $O(n^2)$。標数で割らない。基底変換は前計算 $O(n^3)$、1 回 $O(n^2)$。
- 以下は拡大体演算を 1 とする。べき和は $O(\log n)$、一括逆元は要素数に線形。$k$ 乗根の判定・個数は $O(\log q)$ 回の乗算と整数 gcd。全解の保持は定数個の元で済み、i 番目の取得は $O(\log(i+1))$、列挙は出力数に線形。
- $d=\gcd(k,q-1)$、$m=(q-1)/d$ とする。非零解の存在条件は $x^m=1$。存在すれば $y^d=x^{(k/d)^{-1}\bmod m}$ に帰着し、d の素因数を順に外す。各段階で $b^m=1$ なら任意の $\ell$ 乗根 z は $z^{m\ell}=1$ を満たす。よって途中で選ぶ根に依存せず、次は m を $m\ell$ に更新できる。
- 平方根には Tonelli–Shanks、奇素数乗根には必要な場合に Adleman–Manders–Miller 法を使う。素因数分解と乱択による 1 の根の探索を除き、素因数 $\ell$ 1 個あたり $O((\log q+\ell)\log q)$ 回以内の体演算。大きな $\ell$ が群位数と重複する場合の線形探索は重い。`factorize_64` による整数の素因数分解時間は別途必要。
- 次数 h の非零多項式は $\gcd(f,X^q-X)$ で重複を除き、Cantor–Zassenhaus 法で分割する。標数 2 では絶対トレースを使う。素朴な多項式積による期待 $O(h^2\log q)$ 回の体演算。乱択を使う関数には再現用の seed を指定できる（既定 42）。
- $q>2^{64}$ の場合も `AlgebraicExtension` の算術や [FiniteExtensionTransforms](https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionTransforms.hpp.html) の Frobenius・トレースなどは使える。`FiniteExtensionField<Model>` に独自の体を渡す場合は `Element`、`degree`、`characteristic`、四則用の `zero/one/add/sub/neg/mul/pow/try_inverse`、元と整数の全単射 `index/from_index` を実装する。体の公理と位数の整合性は利用側の前提。
