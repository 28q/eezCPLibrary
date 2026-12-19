---
title: 多項式の Half-GCD・合同式と CRT・剰余環の冪・有理母関数の連続項と累乗和
documentation_of: ../../daily/fps/PolynomialTools.hpp
---

## 問題

多項式の合同式を解く。有理関数の遠い位置から連続する係数を列挙したり、多数の有理関数を一つにまとめたりする。

## API

`eez::daily::fps998`、法 998244353。係数は低次順。GCD と剰余の零多項式は空列。

- `gcd(a,b)` は最高次係数を 1 にした最大公約多項式。両方 0 なら 0。
- `extgcd(a,b)` は $ax+by=g$ を満たす `{gcd,x,y}` を返す。
- `inv_mod(a,m)` は m を法とした a の逆元。存在しないときは `std::nullopt`。`pow_mod(a,k,m)` は非負の 64 ビット整数 k に対する剰余累乗。m は非零。非零定数を法とする場合の代表元は空列。
- `solve_congruence(a,b,m)` は $ax\equiv b\pmod m$ の全解を `PolynomialCongruence{residue,modulus}` で表す。解の法は $m/\gcd(a,m)$ の最高次係数を 1 にしたもの。
- `polynomial_crt(equations)` は多項式の合同式の列をまとめる。法が互いに素でなくてもよく、結果の法はモニックな最小公倍多項式。空入力は 0 mod 1。
  どちらも解がなければ `std::nullopt`。法は非零でなければならず、剰余は法の次数未満に正規化する。
- `rational_window(p,q,start,count)` は p/q の第 start 項から count 個を返す。q の定数項は非零。仮分数も扱え、末尾の添字は 64 ビットを超えてよい。
- `sum_rational(terms)` は `Fraction`（分子・分母の組）の列の和を約分せずに返す。分母は非零。空の和は 0/1。
- `power_sums(a,k)` は $\sum_i a_i^j$ を j=0 から k まで列挙する。0 の 0 乗は 1。

## 計算量

最大入力長を D、$M(n)=O(n\log n)$ とする。
GCD・拡張 GCD・逆元・単一の合同式は上位係数から商をまとめて求める Half-GCD で $O(M(D)\log(D+2))$ 時間。
CRT は総入力長 L、式の個数 r で $O(M(L)\log(L+2)\log(r+2))$ 時間。
剰余累乗は $O(M(D)\log(k+2))$ 時間。
連続項は $O(M(D)\log(\mathrm{start}+2)+M(D+\mathrm{count}))$ 時間。
一括和は総入力長 L、個数 r で $O(M(L)\log(r+2))$ 時間。
累乗和は入力個数 N として $O(M(N)\log(N+2)+M(k+1))$ 時間。
各演算の追加領域は入出力長の和に線形。各畳み込みの全長は $2^{23}$ 以下。連続項は分母次数と count の和が $2^{22}+1$ 以下、k の列挙は $2^{22}-1$ 以下。

## 使用例

~~~cpp
#include "daily/fps/PolynomialTools.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    auto s=solve_congruence({0,2},{0,6},{0,0,1});
    assert(s && s->residue==Series{3} && s->modulus==Series({0,1}));
    auto f=rational_window({0,1},{1,-1,-1},10,4);
    assert(f==Series({55,89,144,233}));
    assert(pow_mod({0,1},5,{-1,0,1})==Series({0,1}));
}
~~~
